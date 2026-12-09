#include "Components/EnemyGolemCombatComponent.h"

#include "MotionWarpingComponent.h"
#include "Characters/EnemyBossCharacter.h"
#include "Characters/EnemyBossAIController.h"
#include "Characters/PlayerCharacter.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"
#include "Characters/GolemRock.h"
#include "Components/PlayerCombatComponent.h"


UEnemyGolemCombatComponent::UEnemyGolemCombatComponent()
{
	
}

void UEnemyGolemCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	//EnemyBossChar = Cast<AEnemyBossCharacter>(OwnerChar);
	//if (!EnemyBossChar) return;
	//
	//BossAIController = Cast<AEnemyBossAIController>(OwnerChar->GetController());
	//if (!BossAIController) return;
	
	PlayerChar = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	
	FString MeshStatus = SkeletalMesh ? SkeletalMesh->GetName() : TEXT("nullptr(メッシュが取れてない！)");
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("SkeletalMesh : %s"), *MeshStatus));
}

//bool UEnemyGolemCombatComponent::ExecuteAttack()
//{
//	if (!EnemyBossChar) return false;
//	
//	if (EnemyBossChar->GetBossState() == EBossEnemyState::Attack)
//	{
//		ExecuteNormalAttack();
//	}
//	else if (EnemyBossChar->GetBossState() == EBossEnemyState::SkillAttack)
//	{
//		ExecuteSkillAttack();
//	}
//	else if (EnemyBossChar->GetBossState() == EBossEnemyState::SpecialAttack)
//	{
//		ExecuteSpecialAttack();
//	}
//	
//	return true;
//}

void UEnemyGolemCombatComponent::ExecuteNormalAttack()
{
	UAnimMontage* SelectMontage = nullptr;

	if (GolemNormalAttackDataAsset && GolemNormalAttackDataAsset->AttackInfos.Num() > 0)
	{
		// 攻撃DAからランダムで通常攻撃を選ぶ
		int32 RandomIndex = FMath::RandRange(0, GolemNormalAttackDataAsset->AttackInfos.Num() - 1);
		// 攻撃情報を保持する
		CurrentAttackInfo = GolemNormalAttackDataAsset->AttackInfos[RandomIndex];
		
		// BossAIControllerへ、後隙の時間を渡す
		BossAIController->SetRecoveryTime(CurrentAttackInfo.RecoveryTime);
		// 値が渡ったかチェック
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, FString::Printf(TEXT("セットされた後隙の時間：%f"), BossAIController->GetRecoveryTime()));
		
		// BossAIControllerへ、攻撃後のクールダウンの値を渡す
		BossAIController->SetCooldownTime(CurrentAttackInfo.CooldownTime);			
		// 値が渡ったかチェック
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, FString::Printf(TEXT("セットされたクールダウンの時間：%f"), BossAIController->GetCooldownTime()));
		
		// 攻撃AMを取得
		SelectMontage = CurrentAttackInfo.AttackMontages[0];		// 通常攻撃は1つのみしかAttackMontagesにいれないから、常に0
	}
	
	if (SelectMontage)
	{
		EnemyBossChar->PlayAnimMontage(SelectMontage);
		
		UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
		if (!AnimInstance) return;
	
		// デリゲートの設定
		FOnMontageEnded EndedDelegate;
		EndedDelegate.BindUObject(this, &UEnemyGolemCombatComponent::OnAttackMontageEnded);
		AnimInstance->Montage_SetEndDelegate(EndedDelegate, SelectMontage);
	}

	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("【仮デバログ】通常攻撃が選ばれました"));
}

void UEnemyGolemCombatComponent::ExecuteSkillAttack()
{
	UAnimMontage* SelectMontage = nullptr;
	
	if (GolemSkillAttackDataAsset && GolemSkillAttackDataAsset->AttackInfos.Num() > 0)
	{
		// 攻撃情報を保持する
		CurrentAttackInfo = GolemSkillAttackDataAsset->AttackInfos[0];
		
		// 後隙の時間を渡す
		BossAIController->SetRecoveryTime(CurrentAttackInfo.RecoveryTime);
		// 値が渡ったかチェック
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, FString::Printf(TEXT("セットされた後隙の時間：%f"), BossAIController->GetRecoveryTime()));
		
		// 攻撃後のクールタイムの値を渡す
		BossAIController->SetCooldownTime(CurrentAttackInfo.CooldownTime);	
		// 値が渡ったかチェック
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, FString::Printf(TEXT("セットされたクールダウンの時間：%f"), BossAIController->GetCooldownTime()));
		
		// 攻撃AMを取得
		SelectMontage = CurrentAttackInfo.AttackMontages[0];
	}
	
	if (SelectMontage)
	{
		EnemyBossChar->PlayAnimMontage(SelectMontage);
		
		UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
		if (!AnimInstance) return;
	
		// デリゲートの設定
		FOnMontageEnded EndedDelegate;
		EndedDelegate.BindUObject(this, &UEnemyGolemCombatComponent::OnAttackMontageEnded);
		AnimInstance->Montage_SetEndDelegate(EndedDelegate, SelectMontage);
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("【仮デバログ】スキル攻撃が選ばれました"));
}

void UEnemyGolemCombatComponent::ExecuteSpecialAttack()
{
	UAnimMontage* SelectMontage = nullptr;

	if (GolemSpecialAttackDataAsset && GolemSpecialAttackDataAsset->AttackInfos.Num() > 0)
	{
		// 一つ目の攻撃情報を保持する
		CurrentAttackInfo = GolemSpecialAttackDataAsset->AttackInfos[0];
		
		// BossAIControllerへ、後隙の時間を渡す
		BossAIController->SetRecoveryTime(CurrentAttackInfo.RecoveryTime);
		// 値が渡ったかチェック
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, FString::Printf(TEXT("セットされた後隙の時間：%f"), BossAIController->GetRecoveryTime()));
		
		// BossAIControllerへ、攻撃後のクールダウンの値を渡す
		BossAIController->SetCooldownTime(CurrentAttackInfo.CooldownTime);			
		// 値が渡ったかチェック
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, FString::Printf(TEXT("セットされたクールダウンの時間：%f"), BossAIController->GetCooldownTime()));
		
		// 攻撃AMを取得
		SelectMontage = CurrentAttackInfo.AttackMontages[0];		// まず溜めのアニメーションを再生
	}
	
	UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
	if (!AnimInstance) return;
	
	// 再生
	if (SelectMontage)
	{
		EnemyBossChar->PlayAnimMontage(SelectMontage);
		
		// デリゲートの設定
           FOnMontageEnded EndedDelegate;
           EndedDelegate.BindUObject(this, &UEnemyGolemCombatComponent::OnChargeSpecialAttackMontageEnded);
           AnimInstance->Montage_SetEndDelegate(EndedDelegate, SelectMontage);
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("【仮デバログ】スペシャル攻撃が選ばれました"));
}

void UEnemyGolemCombatComponent::OnChargeSpecialAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("スペシャル攻撃は中断！"));
		
		// 中断も通知する
		OnAttackSequenceFinished.Broadcast(true);
		
		return;		// 中断されたら以下を読まない
	}
	
	UAnimMontage* SelectMontage = nullptr;
	
	SelectMontage = CurrentAttackInfo.AttackMontages[1];		// 攻撃AM
	
	if (SelectMontage)
	{
		EnemyBossChar->PlayAnimMontage(SelectMontage);
		
		UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
		if (!AnimInstance) return;
		
		// デリゲートの設定
		FOnMontageEnded EndedDelegate;
		EndedDelegate.BindUObject(this, &UEnemyGolemCombatComponent::OnAttackMontageEnded);
		AnimInstance->Montage_SetEndDelegate(EndedDelegate, SelectMontage);
		
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("【仮デバログ】スペシャル攻撃開始！"));
	}
}

//void UEnemyGolemCombatComponent::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
//{
//	if (bInterrupted)
//	{
//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("スペシャル攻撃は中断！"));
//	}
//	
//	OnAttackSequenceFinished.Broadcast(bInterrupted);
//}

void UEnemyGolemCombatComponent::UpdateWarpTarget()
{
	if (!EnemyBossChar || !PlayerChar.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("EnemyCharもしくはPlayerCharがない！"));
		return;
	}
	
	if (UMotionWarpingComponent* MotionWarpComp = EnemyBossChar->FindComponentByClass<UMotionWarpingComponent>())
	{
		// ゴーレムとプレイヤーの座標を取得
		FVector GolemLocation = EnemyBossChar->GetActorLocation();
		FVector PlayerLocation = PlayerChar->GetActorLocation();
		
		// ゴーレムからプレイヤーへの方向ベクトルを計算
		FVector DirToPlayer = (PlayerLocation - GolemLocation).GetSafeNormal2D();
		if (DirToPlayer.IsNearlyZero()) return;		// 計算結果が0なら戻す
		
		// 追従する位置の更新
		FMotionWarpingTarget Target;										// 構造体の設定
		Target.Name = WarpTargetName;
		float Distance = FVector::Dist2D(PlayerLocation, GolemLocation);	// ワープ地点がゴーレムの後ろ側にならないようにする
		PredictedImpactLocation = PlayerLocation;
		Target.Location = (Distance > ImpactReachDistance) ? PlayerLocation - DirToPlayer * ImpactReachDistance : GolemLocation;
		Target.Rotation = DirToPlayer.Rotation();
		Target.bFollowComponent = false;								// コンポーネントの追従をオフにする
		
		MotionWarpComp->AddOrUpdateWarpTarget(Target);
	}
}

//void UEnemyGolemCombatComponent::HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType)
//{
//	if (!EnemyBossChar || EnemyBossChar->IsDead()) return;
//	
//	// スタン値を取得して加算
//	EnemyBossChar->AddStunValue(StunValue);
//}

//void UEnemyGolemCombatComponent::StartAttackTrace()
//{
//	if (!SkeletalMesh)
//	{
//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("SkeletalMeshがnullptrになってる！"));
//		return;
//	}
//	
//	// 今回の攻撃で使われるソケットを取得
//	CurrentAttackSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_1;
//	// ソケットの位置を取得
//	PrevLocation = SkeletalMesh->GetSocketLocation(CurrentAttackSocket);
//	
//	// リストをクリア
//	AlreadyHitActors.Empty();
//}

//void UEnemyGolemCombatComponent::TickAttackTrace()
//{
//	if (!SkeletalMesh) return;
//	
//	// ソケットの今の位置を取得
//	CurrentLocation = SkeletalMesh->GetSocketLocation(CurrentAttackSocket);
//	
//	// データに応じてトレースの形を切り替え
//	FCollisionShape CollisionShape;
//	switch (CurrentAttackInfo.AttackTrace.Shape)
//	{
//	case ETraceShape::Sphere:
//		CollisionShape = FCollisionShape::MakeSphere(CurrentAttackInfo.AttackTrace.ShapeSize.X);
//		break;
//		
//	case ETraceShape::Box:
//		CollisionShape = FCollisionShape::MakeBox(CurrentAttackInfo.AttackTrace.ShapeSize);
//		break;
//		
//	case ETraceShape::Capsule:
//		CollisionShape = FCollisionShape::MakeCapsule(CurrentAttackInfo.AttackTrace.ShapeSize.X, CurrentAttackInfo.AttackTrace.ShapeSize.Y);
//		break;
//	}
//	
//	// トレースの実行
//	TArray<FHitResult> HitResults;
//	FCollisionQueryParams QueryParams;
//	QueryParams.AddIgnoredActor(EnemyBossChar);
//	
//	bool bHit = GetWorld()->SweepMultiByChannel(
//		HitResults,
//		PrevLocation,
//		CurrentLocation,
//		FQuat::Identity,
//		ECC_Pawn,
//		CollisionShape,
//		QueryParams
//	);
//	
//	// 当たり判定をデバッグ表示
//	switch (CurrentAttackInfo.AttackTrace.Shape)
//	{
//	case ETraceShape::Sphere:
//		DrawDebugSphere(GetWorld(), CurrentLocation, 
//			CurrentAttackInfo.AttackTrace.ShapeSize.X, 16, 
//			FColor::Yellow, false, 0.0f, 0, 1.0f);
//		break;
//	case ETraceShape::Box:
//		DrawDebugBox(GetWorld(), CurrentLocation, 
//			CurrentAttackInfo.AttackTrace.ShapeSize, FColor::Yellow, 
//			false, 0.0f, 0, 1.0f);
//		break;
//	case ETraceShape::Capsule:
//		DrawDebugCapsule(GetWorld(), CurrentLocation, 
//			CurrentAttackInfo.AttackTrace.ShapeSize.Y, CurrentAttackInfo.AttackTrace.ShapeSize.X, 
//			FQuat::Identity, FColor::Yellow, false, 0.0f, 0, 1.0f);
//		break;
//	}
//	
//	// ヒットした敵への処理
//	if (bHit)
//	{
//		for (const FHitResult& Hit : HitResults)
//		{
//			AActor* HitActor = Hit.GetActor();
//			// 有効なアクター、かつまだ攻撃が当たってない敵の場合
//			if (HitActor && !AlreadyHitActors.Contains(HitActor))
//			{
//				// 重複防止、リストに追加
//				AlreadyHitActors.Add(HitActor);
//				
//				if (HitActor->Implements<UDamageableInterface>())
//				{
//					IDamageableInterface::Execute_ApplyDamage(HitActor, CurrentAttackInfo.Damage, 0.0f, OwnerChar, CurrentAttackInfo.HitReaction);
//				}
//				
//				// ヒットSE処理
//				if (CurrentAttackInfo.HitSound)
//				{
//					UGameplayStatics::PlaySoundAtLocation(this, CurrentAttackInfo.HitSound, Hit.ImpactPoint);
//				}
//				
//				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("ここが読まれてる"));
//				
//				// カメラシェイクを再生
//				//if (CurrentNormalAttackInfo.CameraShake)
//				//{
//				//	PlayHitCameraShake(CurrentNormalAttackInfo.CameraShake);
//				//}
//			}
//		}
//	}
//	
//	// 今のフレームの位置を1フレーム前の位置に保存
//	PrevLocation = CurrentLocation;
//}

//void UEnemyGolemCombatComponent::EndAttackTrace()
//{
//	Super::EndAttackTrace();
//}

FVector UEnemyGolemCombatComponent::GetBothHandsCenter() const
{	
	FName LeftHandSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_1;
	FName RightHandSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_2;
	
	if (!SkeletalMesh)
	{
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("スケルタルメッシュがNullptr！"));
		return FVector::ZeroVector;
	}
	
	FVector LeftLocation = SkeletalMesh->GetSocketLocation(LeftHandSocket);
	FVector RightLocation = SkeletalMesh->GetSocketLocation(RightHandSocket);
	
	if (LeftLocation.IsZero() || RightLocation.IsZero())
	{
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("値が正しく取得出来てない！！"));
		return FVector::ZeroVector;
	}
	
	return (LeftLocation + RightLocation) / 2.0f;
}

FVector UEnemyGolemCombatComponent::GetGroundImpactLocation() const
{
	FVector CenterLocation = GetBothHandsCenter();
	if (CenterLocation.IsZero())
	{
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("両手の真ん中の座標が取得できてない！"));
		return FVector::ZeroVector;
	}
	
	FVector StartLocation = CenterLocation;
	FVector EndLocation = CenterLocation - GroundTraceOffset;		// 地面への探索距離
	
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(EnemyBossChar);
	
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		StartLocation,
		EndLocation,
		ECC_Visibility,
		QueryParams
	);
	
	return bHit ? HitResult.ImpactPoint : CenterLocation;
}

void UEnemyGolemCombatComponent::ExecuteImpactTrace()
{
	// リストをクリアする
	AlreadyHitActors.Empty();
	
	FVector ImpactLocation = GetGroundImpactLocation();
	
	// データに応じてトレースの形を切り替え
	FCollisionShape CollisionShape;
	switch (CurrentAttackInfo.AttackTrace.Shape)
	{
	case ETraceShape::Sphere:
		CollisionShape = FCollisionShape::MakeSphere(CurrentAttackInfo.AttackTrace.ShapeSize.X);
		break;
		
	case ETraceShape::Box:
		CollisionShape = FCollisionShape::MakeBox(CurrentAttackInfo.AttackTrace.ShapeSize);
		break;
		
	case ETraceShape::Capsule:
		CollisionShape = FCollisionShape::MakeCapsule(CurrentAttackInfo.AttackTrace.ShapeSize.X, CurrentAttackInfo.AttackTrace.ShapeSize.Y);
		break;
	}
	
	// トレースの実行
	TArray<FOverlapResult> OverlapResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(EnemyBossChar);
	
	bool bHit = GetWorld()->OverlapMultiByChannel(
		OverlapResults,
		ImpactLocation,
		FQuat::Identity,
		ECC_Pawn,
		CollisionShape,
		QueryParams
	);
	
	// 当たり判定をデバッグ表示
	switch (CurrentAttackInfo.AttackTrace.Shape)
	{
	case ETraceShape::Sphere:
		DrawDebugSphere(GetWorld(), ImpactLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize.X, 16, 
			FColor::Yellow, false, 0.0f, 0, 1.0f);
		break;
	case ETraceShape::Box:
		DrawDebugBox(GetWorld(), ImpactLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize, FColor::Yellow, 
			false, 0.0f, 0, 1.0f);
		break;
	case ETraceShape::Capsule:
		DrawDebugCapsule(GetWorld(), ImpactLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize.Y, CurrentAttackInfo.AttackTrace.ShapeSize.X, 
			FQuat::Identity, FColor::Yellow, false, 0.0f, 0, 1.0f);
		break;
	}
	
	// ヒットした敵への処理
	if (bHit)
	{
		for (const FOverlapResult& Result : OverlapResults)
		{
			AActor* HitActor = Result.GetActor();
			// 有効なアクター、かつまだ攻撃が当たってない敵の場合
			if (HitActor && !AlreadyHitActors.Contains(HitActor))
			{
				// 重複防止、リストに追加
				AlreadyHitActors.Add(HitActor);
				
				if (HitActor->Implements<UDamageableInterface>())
				{
					IDamageableInterface::Execute_ApplyDamage(HitActor, CurrentAttackInfo.Damage, 0.0f, OwnerChar, CurrentAttackInfo.HitReaction);
				}
				
				// ヒットSE処理
				if (CurrentAttackInfo.HitSound)
				{
					UGameplayStatics::PlaySoundAtLocation(this, CurrentAttackInfo.HitSound, HitActor->GetActorLocation());
				}
				
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("ここが読まれてる"));
				
				// カメラシェイクを再生
				//if (CurrentNormalAttackInfo.CameraShake)
				//{
				//	PlayHitCameraShake(CurrentNormalAttackInfo.CameraShake);
				//}
			}
		}
	}
}

void UEnemyGolemCombatComponent::SpawnRock()
{
	if (!RockClass || !EnemyBossChar) return;
	if (!SkeletalMesh) return;
	
	// ソケットがあるか確認
	if (!SkeletalMesh->DoesSocketExist(RockSocketName))
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("ソケットがないよ"));
		return;
	}
	
	// ソケットの位置と回転を取得
	const FTransform SocketTransform = SkeletalMesh->GetSocketTransform(RockSocketName);
	const FVector SpawnLocation = SocketTransform.GetLocation();
	const FRotator SpawnRotation = SocketTransform.GetRotation().Rotator();
	
	if (!PlayerChar.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("PlayerCharがないよ"));
		return;
	}
	
	// 投げる瞬間のプレイヤーの位置を取得
	const FVector TargetLocation = PlayerChar->GetActorLocation();
	
	// 発射方向を計算
	FVector LaunchDirection = TargetLocation - SpawnLocation;
	LaunchDirection.Normalize();
	
	// 仮の発射速度
	const FVector LaunchVelocity = LaunchDirection * RockLaunchSpeed;
	
	// 生成時の設定
	FActorSpawnParameters Params;
	Params.Owner = EnemyBossChar;
	Params.Instigator = EnemyBossChar;															// 岩を投げた主体をゴーレムにする
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;		// AlwaysSpawn：正誠一に衝突物があっても生成を試みる
	
	// 岩を生成
	AGolemRock* Rock = GetWorld()->SpawnActor<AGolemRock>(
		RockClass,
		SpawnLocation,
		SpawnRotation,
		Params
	);
	
	if (!Rock) return;
	
	// 岩の発射
	Rock->Launch(LaunchVelocity, CurrentAttackInfo.Damage, EnemyBossChar, CurrentAttackInfo.HitReaction);
}

void UEnemyGolemCombatComponent::ShowAttackIndicator()
{
	if (!EnemyBossChar || !IndicatorMesh) return;
	
	// 初回だけ作る
	if (!IndicatorComponent)
	{
		IndicatorComponent = NewObject<UStaticMeshComponent>(EnemyBossChar);				// コンポーネントの生成
		IndicatorComponent->SetStaticMesh(IndicatorMesh);								// 表示する形を指定
		if (IndicatorMaterial)
		{
			IndicatorComponent->SetMaterial(0, IndicatorMaterial);				// マテリアルの設定（0：マテリアルスロットの番号）
		}
		
		// 判定と影はなしに設定
		IndicatorComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		IndicatorComponent->SetCastShadow(false);
		
		// ゴーレムが動いても、勝手に動かないように設定
		IndicatorComponent->SetUsingAbsoluteLocation(true);
		IndicatorComponent->SetUsingAbsoluteRotation(true);
		IndicatorComponent->SetUsingAbsoluteScale(true);
		
		IndicatorComponent->RegisterComponent();
		IndicatorComponent->AttachToComponent(EnemyBossChar->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
	}
	
	// 表示の範囲
	const float Radius = CurrentAttackInfo.AttackTrace.ShapeSize.X;
	const float Scale = (Radius * 2.0f) / 100.0f;
	IndicatorComponent->SetWorldScale3D(FVector(Scale, Scale, 1.0f));
	
	UpdateAttackIndicator();
	IndicatorComponent->SetVisibility(true);
}

void UEnemyGolemCombatComponent::UpdateAttackIndicator()
{
	if (!IndicatorComponent) return;
	
	FVector Location = PredictedImpactLocation;
	Location.Z = IndicatorHeightOffset;
	IndicatorComponent->SetWorldLocation(Location);
}

void UEnemyGolemCombatComponent::HideAttackIndicator()
{
	if (IndicatorComponent)
	{
		IndicatorComponent->SetVisibility(false);
	}
}

//bool UEnemyGolemCombatComponent::ExecuteStagger()
//{
//	if (!EnemyBossChar || !GolemDataAsset) return false;
//	
//	UAnimMontage* Montage = nullptr;
//	
//	if (GolemDataAsset->ReactionInfo.StaggerMontage != nullptr)
//	{
//		Montage = GolemDataAsset->ReactionInfo.StaggerMontage;
//	}
//	
//	if (Montage)
//	{
//		EnemyBossChar->PlayAnimMontage(Montage);
//		
//		UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
//		if (!AnimInstance) return false;
//		
//		// デリゲートの設定
//		FOnMontageEnded EndedDelegate;
//		EndedDelegate.BindUObject(this, &UEnemyGolemCombatComponent::OnStaggerEnd);
//		AnimInstance->Montage_SetEndDelegate(EndedDelegate, Montage);
//	}
//	
//	return true;
//}
//
//void UEnemyGolemCombatComponent::OnStaggerEnd(UAnimMontage* Montage, bool bInterrupted)
//{
//	if (bInterrupted)
//	{
//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("よろけは中断！"));
//	}
//	
//	OnStaggerFinished.Broadcast(bInterrupted);
//}
//
//bool UEnemyGolemCombatComponent::ExecuteStun()
//{
//	if (!EnemyBossChar || !GolemDataAsset) return false;
//	
//	// DAからスタン時間を取得
//	const float StunTime = GolemDataAsset->ReactionInfo.StunTime;
//	if (StunTime <= 0.0f) return false;
//	
//	UAnimMontage* Montage = nullptr;
//	
//	if (GolemDataAsset->ReactionInfo.StunMontage != nullptr)
//	{
//		Montage = GolemDataAsset->ReactionInfo.StunMontage;
//	}
//	
//	if (Montage)
//	{
//		EnemyBossChar->PlayAnimMontage(Montage);
//	}
//	
//	// 念のため、以前のタイマーが残ってれば解除
//	GetWorld()->GetTimerManager().ClearTimer(StunTimerHandle);
//	
//	// タイマーの設定
//	GetWorld()->GetTimerManager().SetTimer(
//		StunTimerHandle,
//		this,
//		&UEnemyGolemCombatComponent::OnStunEnd,
//		StunTime,
//		false
//	);
//	
//	return true;
//}
//
//void UEnemyGolemCombatComponent::OnStunEnd()
//{
//	if (!EnemyBossChar) return;
//	// アニメーションを止める
//	EnemyBossChar->StopAnimMontage();
//	
//	// スタン終了を通知する
//	OnStunFinished.Broadcast();
//}
//
//void UEnemyGolemCombatComponent::CancelStun()
//{
//	// タイマーをクリアする
//	GetWorld()->GetTimerManager().ClearTimer(StunTimerHandle);
//}
//
//bool UEnemyGolemCombatComponent::PlayDeathMontage()
//{
//	if (!EnemyBossChar || !GolemDataAsset) return false;
//	
//	// 実行中のを止める
//	CancelStun();
//	HideAttackIndicator();
//	
//	// 再生モンタージュ
//	UAnimMontage* Montage = GolemDataAsset->ReactionInfo.DeathMontage;
//	if (!Montage) return false;
//	
//	UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
//	if (!AnimInstance) return false;
//	
//	// AMの再生
//	EnemyBossChar->PlayAnimMontage(Montage);
//	
//	// デリゲートの設定
//	FOnMontageEnded EndedDelegate;
//	EndedDelegate.BindUObject(this, &UEnemyGolemCombatComponent::OnDeathMontageEnded);
//	AnimInstance->Montage_SetEndDelegate(EndedDelegate, Montage);
//	
//	return true;
//}
//
//void UEnemyGolemCombatComponent::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
//{
//	if (bInterrupted)
//	{
//		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("死亡AMが中断された！"));
//	}
//	
//	if (!EnemyBossChar) return;
//	
//	USkeletalMeshComponent* Mesh = EnemyBossChar->GetMesh();
//	if (!Mesh) return;
//	
//	// メッシュをラグドールに切り替える
//	Mesh->SetCollisionProfileName(TEXT("Ragdoll"));
//	Mesh->SetSimulatePhysics(true);
//	Mesh->SetAllBodiesPhysicsBlendWeight(1.0f);				// 物理シミュレーションの比重
//	
//	GetWorld()->GetTimerManager().SetTimer(
//		RagdollTimerHandle,
//		this,
//		&UEnemyGolemCombatComponent::OnRagdollTimeFinished,
//		RagdollDuration,
//		false
//	);
//}
//
//void UEnemyGolemCombatComponent::OnRagdollTimeFinished()
//{
//	OnDeathSequenceFinished.Broadcast();
//}
