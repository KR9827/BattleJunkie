// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyBossAIController.h"

#include "BrainComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/EnemyBossCharacter.h"
#include "Characters/PlayerCharacter.h"
#include "Components/EnemyBossCombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AISenseConfig_Sight.h"


AEnemyBossAIController::AEnemyBossAIController()
{
	
}

void AEnemyBossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	EnemyBossChar = Cast<AEnemyBossCharacter>(InPawn);
	if (!EnemyBossChar) return;
	
	BossCombatComponent = Cast<UEnemyBossCombatComponent>(EnemyBossChar->GetCombatComponent());
	if (!BossCombatComponent) return;
	
	// デリゲートを登録する
	BossStunnedHandle = EnemyBossChar->OnBossStunned.AddUObject(this, &AEnemyBossAIController::HandleBossStunned);
	BossStaggerHandle = EnemyBossChar->OnBossStagger.AddUObject(this, &AEnemyBossAIController::HandleBossStagger);
	
	// BTアセットがセットされてたら実行する
	if (UBehaviorTree* BT = EnemyBossChar->GetBehaviorTreeAsset())
	{
		RunBehaviorTree(BT);
	}
	
	// 戦闘が開始されるまでは待機
	if (BrainComponent)
	{
		BrainComponent->PauseLogic("Intro");		// 一時停止
	}
	
	// 距離をランダムで定める
	CombatRange = FMath::FRandRange(BossCombatComponent->GetCombatRangeMin(), BossCombatComponent->GetCombatRangeMax());
}

void AEnemyBossAIController::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyBossAIController::OnUnPossess()
{
	if (EnemyBossChar)
	{
		// デリゲートを解除
        EnemyBossChar->OnBossStunned.Remove(BossStunnedHandle);
        BossStunnedHandle.Reset();
        EnemyBossChar->OnBossStagger.Remove(BossStaggerHandle);
        BossStaggerHandle.Reset();
	}
	
	Super::OnUnPossess();
}

void AEnemyBossAIController::StartBattleLogic()
{
	if (BrainComponent)
	{
		BrainComponent->ResumeLogic("Intro");			// 再開
		UE_LOG(LogTemp, Warning, TEXT("BTの動きを再開させる！！"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("BrainComponentがnullptr！！"));
	}
}

void AEnemyBossAIController::HandleBossDeath()
{
	ChangeBossState(EBossEnemyState::Dead);
	StopMovement();
	// BTを止める
	StopBattleLogic("Boss is Dead");
}

void AEnemyBossAIController::StopBattleLogic(FString Reason)
{
	if (BrainComponent)
	{
		FString String = Reason; 
		BrainComponent->StopLogic(String);		// 止める
		UE_LOG(LogTemp, Warning, TEXT("BTの動きを止める！！"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("BrainComponentがnullptr！！"));
	}
}

void AEnemyBossAIController::OnTargetDetected(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor) return;
	
	// 見つけた相手がプレイヤーの時
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(Actor))
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			GetBBChecked()->SetValueAsObject(TargetActorKeyName, Player);
			// デバログ
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Player Lock"));
			
			// 状態をCombatにする
			ChangeBossState(EBossEnemyState::Combat);
		}
		else
        {
        	// タイマーと値をクリアする
        	GetBBChecked()->ClearValue(TargetActorKeyName);
        	GetWorld()->GetTimerManager().ClearTimer(DistanceCheckTimerHandle);
        	
        	ChangeBossState(EBossEnemyState::Idle);
        }
	}
}

AActor* AEnemyBossAIController::GetTargetActor()
{
	return Cast<AActor>(GetBBChecked()->GetValueAsObject(TargetActorKeyName));
}

void AEnemyBossAIController::UpdateDistance()
{
	APawn* MyPawn = GetPawn();
	if (!MyPawn) return;
	
	// BBから現在のターゲットを取得
	AActor* TargetActor = GetTargetActor();
	if (!TargetActor) return;
	
	// プレイヤーとの距離を計算
	DistanceToPlayer = FVector::Dist(MyPawn->GetActorLocation(), TargetActor->GetActorLocation());
	
	// 距離を渡す
	//UpdateStateFromDistance(Distance);
}

void AEnemyBossAIController::UpdateStateFromDistance(float Distance)
{
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(GetPawn());
	if (!Boss) return;
	
	// 仮の処理
	bool bInCombatRange = (Distance <= CombatRange);
	GetBBChecked()->SetValueAsBool(BInCombatRangeKeyName, bInCombatRange);
	
	EBossEnemyState CurrentState = Boss->GetBossState();
	if (CurrentState == EBossEnemyState::Chase || CurrentState == EBossEnemyState::Combat)
	{
		// 範囲に入ったらCombat状態にする
		if (bInCombatRange && CurrentState == EBossEnemyState::Chase)
		{
			ChangeBossState(EBossEnemyState::Combat);
		}
		// 範囲外ならChase状態にする
		else if (!bInCombatRange && CurrentState == EBossEnemyState::Combat)
		{
			ChangeBossState(EBossEnemyState::Chase);
		}
	}
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, bInCombatRange ? TEXT("In Range : Fight") : TEXT("Chase"));
}

void AEnemyBossAIController::ChangeBossState(EBossEnemyState NewState)
{
	if (GEngine)
	{
		FString BossStateName = UEnum::GetValueAsString(NewState);
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("State Changed to: %s"), *BossStateName));
	}	
	
	if (!EnemyBossChar || EnemyBossChar->GetBossState() == NewState) return;
	
	// 状態が死亡なら他の状態へ遷移しない
	if (EnemyBossChar->GetBossState() == EBossEnemyState::Dead) return;
	
	// キャラがもつ状態を変更する
	EnemyBossChar->SetBossState(NewState);
	// BBも変更する
	GetBBChecked()->SetValueAsEnum(StateKeyName, static_cast<uint8>(NewState));
	
	// 移動速度の反映
	ApplyMovementByState(NewState);
	
	// 変更後のデバログ
	if (GEngine)
	{
		FString BossStateName = UEnum::GetValueAsString(NewState);
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("State Changed to: %s"), *BossStateName));
	}
}

void AEnemyBossAIController::DecideAttack()
{
	
}

void AEnemyBossAIController::ApplyMovementByState(EBossEnemyState State)
{
	
}

void AEnemyBossAIController::SetMovementFacingDirection(AEnemyBossCharacter* Boss, UCharacterMovementComponent* MoveComp, float Speed)
{
	MoveComp->MaxWalkSpeed = Speed;
	MoveComp->bOrientRotationToMovement = true;		// 移動方向を向く
	Boss->bUseControllerRotationYaw = false;
	ClearFocus(EAIFocusPriority::Gameplay);			// プレイヤーへの注視をしない
}

void AEnemyBossAIController::SetMovementFacingTarget(AEnemyBossCharacter* Boss, UCharacterMovementComponent* MoveComp, float Speed, AActor* TargetActor)
{
	MoveComp->MaxWalkSpeed = Speed;
	MoveComp->bOrientRotationToMovement = false;
	Boss->bUseControllerRotationYaw = true;
	if (TargetActor)
	{
		SetFocus(TargetActor);
	}
}

void AEnemyBossAIController::MoveAroundPlayer()
{
	if (!EnemyBossChar) return;
	
	// 対象のプレイヤーをBBから取得
	AActor* TargetActor = GetTargetActor();
	if (!TargetActor) return;
	
	// 自分と対象ターゲットの位置を取得
	FVector CurrentLocation = EnemyBossChar->GetActorLocation();
	FVector CurrentTargetLocation = TargetActor->GetActorLocation();
	
	// ===== 移動先の座標 =====
	// ターゲットから自分へのベクトル
	FVector ToCurrent = CurrentLocation - CurrentTargetLocation;
	// 高低差は無視
	ToCurrent.Z = 0.0f;
	// 指定した角度だけ回転させる
	float AngleDegree = FMath::FRandRange(-45.0f, 45.0f);
	FVector RotatedVector = ToCurrent.RotateAngleAxis(AngleDegree, FVector(0.0f, 0.0f, 1.0f));
	// ベクトルの長さを指定の半径に調整する
	float Radius = FMath::FRandRange(BossCombatComponent->GetCombatRangeMin(), BossCombatComponent->GetCombatRangeMax());
	RotatedVector.Normalize();
	RotatedVector *= Radius;
	// 移動先の座標
	FVector GoalLocation = CurrentTargetLocation + RotatedVector;
	// 目標地点をBBへ渡す
	GetBBChecked()->SetValueAsVector(MoveLocationKeyName, GoalLocation);
	
	//{
	//	// ======== 移動方向の向きと角度（アニメーション用） ===========
	//	// 現在地から目的地点へのベクトル
	//	FVector MoveVector = (GoalLocation - CurrentLocation).GetSafeNormal2D();	// xy平面でベクトルを正規化
	//	// 自分（敵キャラ）の正面と移動先とのベクトルの間の角度を計算
	//	FVector CurrentForward = EnemyBossChar->GetActorForwardVector().GetSafeNormal2D();
	//	CurrentForward.Z = 0.0;
	//	float Dot = FMath::Clamp(FVector::DotProduct(CurrentForward, MoveVector), -1.0f, 1.0f);		// 内積の計算
	//	float Angle = FMath::RadiansToDegrees(FMath::Acos(Dot));
	//	// 移動先のベクトルが自分の正面からみてどっちの向きか計算する
	//	FVector Axis = FVector::CrossProduct(CurrentForward, MoveVector);		// 外積の計算
	//	// 移動先の角度（外積のZ値：負だと右、正だと左）
	//	float MoveAngle = (Axis.Z < 0.0f) ? -Angle : Angle;
	//}
}

void AEnemyBossAIController::DecideNextAction()
{	
	
}

void AEnemyBossAIController::StartAttackCooldown()
{
	AttackCooldownEndTime = GetWorld()->GetTimeSeconds() + PendingCooldownTime;
	
	PendingCooldownTime = 0.0f;
}

bool AEnemyBossAIController::CanAttack() const
{
	float CurrentTime = GetWorld()->GetTimeSeconds();
	
	return CurrentTime >= AttackCooldownEndTime;
}

void AEnemyBossAIController::HandleBossStunned()
{
	ChangeBossState(EBossEnemyState::Stun);
}

void AEnemyBossAIController::HandleBossStagger()
{
	ChangeBossState(EBossEnemyState::Stagger);
}
