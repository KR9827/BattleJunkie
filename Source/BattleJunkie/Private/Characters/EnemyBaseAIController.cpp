#include "Characters/EnemyBaseAIController.h"
#include "Characters/EnemyCharacter.h"
#include "Characters/PlayerCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/EnemyBaseCombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "_Core/EnemyCombatManagerSubsystem.h"

AEnemyBaseAIController::AEnemyBaseAIController()
{
	// 知覚コンポーネントの作成
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>("AIPerception");
	// 視覚の設定の作成
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	
	// 視野角
	SightConfig->PeripheralVisionAngleDegrees = 180.0f;		// 視野角180度 → 全方位
	// 見える距離
	SightConfig->SightRadius = 1000.0f;
	
	// 敵、味方、中立を検知対象にする
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	
	// 知覚コンポーネントに視覚設定を登録
	AIPerception->ConfigureSense(*SightConfig);
	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
	
	// 何かを見つけた時に呼ばれる関数を登録
	AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyBaseAIController::OnTargetDetected);
}

void AEnemyBaseAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	EnemyChar = Cast<AEnemyCharacter>(InPawn);
	if (!EnemyChar) return;
	
	//EnemyBaseCombatComponent = Cast<UEnemyBaseCombatComponent>(EnemyChar->GetCombatComponent());
	//if (EnemyBaseCombatComponent)
	//{
	//	// 敵キャラクター側が持っている固有のMin/Maxを使って、この個体の距離をランダム決定！
	//	CombatRange = FMath::FRandRange(EnemyBaseCombatComponent->GetCombatRangeMin(), EnemyBaseCombatComponent->GetCombatRangeMax());
	//}
	
	// BTアセットがセットされてたら実行する
	if (UBehaviorTree* BT = EnemyChar->GetBehaviorTreeAsset())
	{
		RunBehaviorTree(BT);
	}
}

void AEnemyBaseAIController::BeginPlay()
{
	Super::BeginPlay();
	
}

void AEnemyBaseAIController::OnUnPossess()
{
	// タイマーを止める
	GetWorld()->GetTimerManager().ClearTimer(DistanceCheckTimerHandle);
	
	// もし攻撃権を持ってたら、返却する
	if (bIsHoldingToken)
	{
		if (auto* Manager = GetWorld()->GetSubsystem<UEnemyCombatManagerSubsystem>())
		{
			Manager->ReleaseAttackToken(EnemyChar->GetEnemyAttackType());
			bIsHoldingToken = false;
			
			// デバッグログ
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Token Released"));
		}
	}
	
	Super::OnUnPossess();	
}

void AEnemyBaseAIController::OnTargetDetected(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor) return;
	
	// 見つけた相手がAPlayerCharacterの時
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(Actor))
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			GetBBChecked()->SetValueAsObject(TargetActorKeyName, Player);
			// debug log
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Player Lock"));
			
			// 状態をChaseにする
			ChangeEnemyState(EEnemyState::Fighting);
			
			// 0.2秒毎に距離をチェックする
			//if (!GetWorld()->GetTimerManager().IsTimerActive(DistanceCheckTimerHandle))
			//{
			//	GetWorld()->GetTimerManager().SetTimer(
			//		DistanceCheckTimerHandle,
			//		this,
			//		&AEnemyBaseAIController::UpdateCombatDistance,
			//		0.2f,
			//		true
			//	);
			//}
		}
		else
		{
			GetBBChecked()->ClearValue(TargetActorKeyName);
			GetWorld()->GetTimerManager().ClearTimer(DistanceCheckTimerHandle);
			
			ChangeEnemyState(EEnemyState::Idle);
		}
	}
}

void AEnemyBaseAIController::UpdateCombatDistance()
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn) return;
	
	// BBから現在のターゲットを取得
	AActor* Target = Cast<AActor>(GetBlackboardComponent()->GetValueAsObject(TargetActorKeyName));
	if (!Target) return;
	
	// プレイヤーとの距離を計算
	float Distance = FVector::Dist(MyPawn->GetActorLocation(), Target->GetActorLocation());
	
	// 現在の距離を渡す
	UpdateStateFromDistance(Distance);
}

void AEnemyBaseAIController::UpdateStateFromDistance(float Distance)
{
	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn());
 	if (!Enemy) return;
	
	// CombatRange内ならtrue
	bool bInCombatRange = (Distance <= CombatRange);
	GetBBChecked()->SetValueAsBool(BInCombatRangeKeyName, bInCombatRange);
	
	// 今の状態を取得	
	EEnemyState CurrentState = Enemy->GetEnemyState();
	// 状態がChaseもしくはFightingのとき
	if (CurrentState == EEnemyState::Chase || CurrentState == EEnemyState::Fighting)
	{
		// Chaseで範囲内に入ったらFightingにする
		if (bInCombatRange && CurrentState == EEnemyState::Chase)
		{
			ChangeEnemyState(EEnemyState::Fighting);
		}
		else if (!bInCombatRange && CurrentState == EEnemyState::Fighting)
		{
			ChangeEnemyState(EEnemyState::Chase);
		}
	}
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, bInCombatRange ? TEXT("In Range : Fight") : TEXT("Chase"));
}

void AEnemyBaseAIController::ChangeEnemyState(EEnemyState NewState)
{
	// 現在の状態をログに表示（何から何に変わったか）
	if (GEngine)
	{
		FString EnemyStateName = UEnum::GetValueAsString(NewState);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("State Changed to: %s"), *EnemyStateName));
	}
	
	if (!EnemyChar || EnemyChar->GetEnemyState() == NewState) return;
	
	// EnemyCharacterがもつCurrentStateを変更する
	EnemyChar->SetEnemyState(NewState);
	// BBも変更する
	GetBBChecked()->SetValueAsEnum(StateKeyName, static_cast<uint8>(NewState));
	
	// 移動速度の反映
	ApplyMovementByState(NewState);
	
	// 攻撃権を返す前に状態が遷移した時、攻撃権を強制的に返す
	if (bIsHoldingToken && NewState != EEnemyState::Attacking)
	{
		if (auto* Manager = GetWorld()->GetSubsystem<UEnemyCombatManagerSubsystem>())
		{
			Manager->ReleaseAttackToken(EnemyChar->GetEnemyAttackType());
			bIsHoldingToken = false;
			
			// デバッグログ
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Token Released"));
		}
	}
	
	// 攻撃状態になったら（攻撃権に取得したら）フラグを立てる
	if (NewState == EEnemyState::Attacking)
	{
		bIsHoldingToken = true;
	}
	
	// デバログ
	if (GEngine)
	{
		FString EnemyStateName = UEnum::GetValueAsString(NewState);
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("State Changed to: %s"), *EnemyStateName));
	}
}

void AEnemyBaseAIController::ApplyMovementByState(EEnemyState State)
{
	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn());
	if (!Enemy) return;
	UCharacterMovementComponent* MoveComp = Enemy->GetCharacterMovement();
	if (!MoveComp) return;
	
	AActor* TargetActor = Cast<AActor>(GetBBChecked()->GetValueAsObject(TargetActorKeyName));
	
	switch (State)
	{
	case EEnemyState::Dead:
		MoveComp->MaxWalkSpeed = 0.0f;
		MoveComp->DisableMovement();							// コンポーネント自体の移動機能をオフにする
		ClearFocus(EAIFocusPriority::Gameplay);
		break;
		
	case EEnemyState::Fighting:
		MoveComp->MaxWalkSpeed = RepositionMoveSpeed;
		MoveComp->bOrientRotationToMovement = false;			// 移動方向を向かない
		if (TargetActor)
		{
			SetFocus(TargetActor);								// プレイヤーを注視する
		}
		break;
		
	case EEnemyState::Attacking:
		MoveComp->MaxWalkSpeed = AttackMoveSpeed;
		MoveComp->bOrientRotationToMovement = false;
		ClearFocus(EAIFocusPriority::Gameplay);					// プレイヤーを注視しなくなる
		break;
		
	default:
		MoveComp->MaxWalkSpeed = ChaseMoveSpeed;
		MoveComp->bOrientRotationToMovement = true;				// 移動方向を向く
		ClearFocus(EAIFocusPriority::Gameplay);
		break;
	}
}

UBlackboardComponent* AEnemyBaseAIController::GetBBChecked()
{
	check(GetBlackboardComponent());
	
	return GetBlackboardComponent();
}

void AEnemyBaseAIController::MoveAroundPlayer()
{
	if (!EnemyChar) return;
	
	AActor* TargetActor = Cast<AActor>(GetBBChecked()->GetValueAsObject(TargetActorKeyName));
	if (!TargetActor) return;
	
	// 使う変数
	FVector CurrentLocation = EnemyChar->GetActorLocation();			// 自分の位置
	FVector TargetLocation = TargetActor->GetActorLocation();			// ターゲットのいる位置
	
	float Radius = FMath::FRandRange(EnemyBaseCombatComponent->GetCombatRangeMin(), EnemyBaseCombatComponent->GetCombatRangeMax());
	float AngleDegree = FMath::FRandRange(-45.0f, 45.0f);	
	
	// ======= 移動先の座標を計算 =======
	// ターゲットから自分へのベクトル
	FVector ToCurrent = CurrentLocation - TargetLocation;
	// 高低差を考えないようにする
	ToCurrent.Z = 0;	
	// ToCurrentを指定した角度だけ回転させる
	FVector RotatedVector = ToCurrent.RotateAngleAxis(AngleDegree, FVector(0, 0, 1));	// FVector(0, 0, 1)：Z軸を中心に回転させる
	// ベクトルの長さを指定の半径に調整する
	RotatedVector.Normalize();			// 正規化
	RotatedVector *= Radius;
	// Resultに反映
	FVector GoalLocation = TargetLocation + RotatedVector;	
	
	// 目標地点をBBへ渡す
	GetBBChecked()->SetValueAsVector(MoveLocationKeyName, GoalLocation);
}
