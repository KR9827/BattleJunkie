#include "Components/PlayerCombatComponent.h"
#include "Characters/EnemyCharacter.h"
#include "Characters/PlayerCharacter.h"
#include "GameFramework/Character.h"
#include "DataAsset/PlayerComboDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/OverlapResult.h"

UPlayerCombatComponent::UPlayerCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	PlayerChar = Cast<APlayerCharacter>(OwnerChar);
	
	// プレイヤーから武器のメッシュを取得しておく
	TArray<UStaticMeshComponent*> StaticMeshComponents;	
	PlayerChar->GetComponents<UStaticMeshComponent>(StaticMeshComponents);
	if (StaticMeshComponents.IsEmpty()) return;
	for (UStaticMeshComponent* MeshComp : StaticMeshComponents)
	{
		if (MeshComp->ComponentHasTag("RightWeapon"))
		{
			RightWeaponMesh = MeshComp;
		}
		else if (MeshComp->ComponentHasTag("LeftWeapon"))
		{
			LeftWeaponMesh = MeshComp;
		}
	}
}

void UPlayerCombatComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	// ----------------
	// ロックオン中の処理
	// ----------------
	if (bIsLockedOn)
	{
		if (!PlayerChar || !LockOnTarget.IsValid())
		{
			StopLockOn();
		}
		else
		{
			// 対象が死亡していたら解除
			AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(LockOnTarget.Get());
			if (!Enemy || Enemy->IsDead())
			{
				StopLockOn();
			}
			else
			{
				// カメラの更新
				PlayerChar->UpdateLockOnCamera(LockOnTarget.Get(), DeltaTime);
			}
		}
	}
	
	// ----------------
	// ドッジ中の旋回処理
	// ----------------
	if (PlayerChar && PlayerChar->GetCurrentPlayerState() == EPlayerState::Dodging)
	{
		// リアルタイムの移動キーの入力を取得
		FVector CurrentInput = PlayerChar->GetMoveInput();
		
		// デバッグ、入力方向が取れているか
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Dodge Dir: %s"), *CurrentInput.ToString()));
		
		// 入力されてる場合は、旋回させる
		if (!CurrentInput.IsNearlyZero())
		{
			FRotator CurrentRotation = OwnerChar->GetActorRotation();
			FRotator TargetRotation = CurrentInput.ToOrientationRotator();
			
			float RotationSpeed = CurrentDodgeData ? CurrentDodgeData->DodgeInfo.DodgeRotationSpeed : 10.0f;
			FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, RotationSpeed);
			
			OwnerChar->SetActorRotation(NewRotation);
		}
	}
}

void UPlayerCombatComponent::HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType)
{
	// 死亡してたら読まない
	if (PlayerChar->IsDead()) return;
	
	// ドッジ中ならキャンセル
	if (PlayerChar->GetCurrentPlayerState() == EPlayerState::Dodging)
	{
		CancelDodge();
	}
	
	// 状態を遷移
	PlayerChar->ChangePlayerState(EPlayerState::TakeHit);
	
	// ここにReactionType、被弾モーション、被弾時のエフェクト、SE再生などの処理を書く
	
	
	// -----------------
	// 仮の処理
	// -----------------
	UAnimInstance* AnimInstance = PlayerChar->GetMesh()->GetAnimInstance();
	if (!AnimInstance) return;
	
	// 前からの被弾のAM
	UAnimMontage* SelectMontage = HitReactDataAsset->HitReactInfo.HitReactForwardMontage;
	if (SelectMontage)
	{
		PlayerChar->PlayAnimMontage(SelectMontage);
	}
	
	FOnMontageEnded EndedDelegate;
	EndedDelegate.BindUObject(this, &UPlayerCombatComponent::OnTakeDamageMontageEnded);
	AnimInstance->Montage_SetEndDelegate(EndedDelegate, SelectMontage);
}

void UPlayerCombatComponent::OnTakeDamageMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("被弾AMが中断された！"));
	}
	
	if (!PlayerChar) return;
	
	if (PlayerChar->GetCurrentPlayerState() == EPlayerState::TakeHit)
	{
		PlayerChar->ChangePlayerState(EPlayerState::Idle);
	}
}

void UPlayerCombatComponent::StartAttackTrace()
{	
	if (!RightWeaponMesh || !LeftWeaponMesh) return;
	
	// 攻撃開始時にどちらの武器で攻撃するかを取得する
	switch (CurrentAttackInfo.AttackHand)
	{
	case EAttackHand::Right:
		CurrentAttackSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_1;
		if (!CurrentAttackSocket.IsNone())
		{
			PrevLocation = RightWeaponMesh->GetSocketLocation(CurrentAttackSocket);
		}
		else
		{
			PrevLocation = OwnerChar->GetActorLocation();
		}
		break;
		
	case EAttackHand::Left:
		CurrentAttackSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_1;
		if (!CurrentAttackSocket.IsNone())
		{
			PrevLocation = LeftWeaponMesh->GetSocketLocation(CurrentAttackSocket);
		}
		else
		{
			PrevLocation = OwnerChar->GetActorLocation();
		}
		break;
		
	case EAttackHand::Both:
		CurrentAttackSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_1;
		FName CurrentAttackSocket_2 = CurrentAttackInfo.AttackTrace.AttackSocketName_2;
		if (!CurrentAttackSocket.IsNone() || !CurrentAttackSocket_2.IsNone())
		{
			PrevLocation = RightWeaponMesh->GetSocketLocation(CurrentAttackSocket);
			PrevLocation_2 = LeftWeaponMesh->GetSocketLocation(CurrentAttackSocket_2);
		}
		else
		{
			PrevLocation = OwnerChar->GetActorLocation();
			PrevLocation_2 = OwnerChar->GetActorLocation();
		}
		break;
	}
	
	// リストをクリア
	AlreadyHitActors.Empty();
}

void UPlayerCombatComponent::TickAttackTrace()
{
	if (!OwnerChar || !OwnerChar->GetMesh()) return;
	
	FName SocketName_1 = CurrentAttackSocket;
	FName SocketName_2 = CurrentAttackInfo.AttackTrace.AttackSocketName_2;
	
	switch (CurrentAttackInfo.AttackHand)
	{
	case EAttackHand::Right:
		// 右手だけトレース
		TraceWeapon(RightWeaponMesh, SocketName_1, PrevLocation);
		break;
		
	case EAttackHand::Left:
		// 左手だけトレース
		TraceWeapon(LeftWeaponMesh, SocketName_1, PrevLocation);
		break;
		
	case EAttackHand::Both:
		// 右手トレース
		TraceWeapon(RightWeaponMesh, SocketName_1, PrevLocation);
		// 左手トレース
		TraceWeapon(LeftWeaponMesh, SocketName_2, PrevLocation_2);
		break;
	}
}

void UPlayerCombatComponent::TraceWeapon(UStaticMeshComponent* WeaponMesh, FName SocketName, FVector& PreviousLocation)
{
	if (!WeaponMesh || SocketName.IsNone() || !GetWorld()) return;
	
	// ソケットの今のワールド座標を取得
	CurrentLocation = WeaponMesh->GetSocketLocation(SocketName);
	// ソケットの今のワールド回転を取得
	FQuat SocketRotation = WeaponMesh->GetSocketRotation(SocketName).Quaternion();
	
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
	TArray<FHitResult> HitResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerChar);			// 自分を除外する
	
	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		PreviousLocation,
		CurrentLocation,
		SocketRotation, //FQuat::Identity,
		ECC_Pawn,
		CollisionShape,
		QueryParams
	);
	
	// 当たり判定をデバッグ表示
	switch (CurrentAttackInfo.AttackTrace.Shape)
	{
	case ETraceShape::Sphere:
		DrawDebugSphere(GetWorld(), CurrentLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize.X, 16, 
			FColor::Yellow, false, 0.0f, 0, 1.0f);
		break;
	case ETraceShape::Box:
		DrawDebugBox(GetWorld(), CurrentLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize, FColor::Yellow, 
			false, 0.0f, 0, 1.0f);
		break;
	case ETraceShape::Capsule:
		DrawDebugCapsule(GetWorld(), CurrentLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize.Y, CurrentAttackInfo.AttackTrace.ShapeSize.X, 
			SocketRotation, FColor::Yellow, false, 0.0f, 0, 1.0f);
		break;
	}
	
	// ヒットした敵への処理
	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			// 有効なアクター、かつまだ攻撃が当たってない敵の場合
			if (HitActor && !AlreadyHitActors.Contains(HitActor))
			{
				// 重複防止、リストに追加
				AlreadyHitActors.Add(HitActor);
				
				if (HitActor->Implements<UDamageableInterface>())
				{
					IDamageableInterface::Execute_ApplyDamage(HitActor, CurrentAttackInfo.Damage, CurrentAttackInfo.StunDamage, OwnerChar, CurrentAttackInfo.HitReaction);
				}
				
				// ヒットSE
				if (CurrentAttackInfo.HitSound)
				{
					UGameplayStatics::PlaySoundAtLocation(this, CurrentAttackInfo.HitSound, Hit.ImpactPoint);
				}
				
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("ここが読まれてる"));
				
				// カメラシェイクを再生
				if (CurrentAttackInfo.CameraShake)
				{
					PlayHitCameraShake(CurrentAttackInfo.CameraShake);
				}
				
				// ヒットストップ
				ApplyHitStop(CurrentAttackInfo.HitStopTime);
			}
		}
	}
	// 今のフレームの位置を1フレーム前の位置に保存
	PreviousLocation = CurrentLocation;
}

void UPlayerCombatComponent::EndAttackTrace()
{
	Super::EndAttackTrace();
	
	ActiveWeaponMesh = nullptr;
	
	PrevLocation = FVector::ZeroVector;
	PrevLocation_2 = FVector::ZeroVector;
}

void UPlayerCombatComponent::PlayHitCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass)
{
	if (!ShakeClass || !OwnerChar) return;
	
	// プレイヤーのコントローラー → カメラマネージャーを取得
	if (APlayerController* PC = Cast<APlayerController>(OwnerChar->GetController()))
	{
		if (PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StartCameraShake(ShakeClass, 1.0);
			
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("カメラシェイクした"));
		}
	}
}

void UPlayerCombatComponent::ApplyHitStop(float HitStopTime)
{
	if (HitStopTime < 0.0f) return;
	
	// プレイヤーの時間の進む速度を変える
	OwnerChar->CustomTimeDilation = TimeDilation;
	// (攻撃を食らった相手も一緒に止める場合は、相手のCustomTimeDilationも変更する)
	
	// 指定した時間が経過したら元に戻す
	GetWorld()->GetTimerManager().SetTimer(
		HitStopTimerHandle,
		this,
		&UPlayerCombatComponent::EndHitStop,
		HitStopTime,
		false
	);
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("ヒットストップした"));
}

void UPlayerCombatComponent::EndHitStop()
{
	if (OwnerChar)
	{
		OwnerChar->CustomTimeDilation = 1.0f;
	}
	
	GetWorld()->GetTimerManager().ClearTimer(HitStopTimerHandle);
}

void UPlayerCombatComponent::ExecuteAttack()
{
	// 今の攻撃データを保持
	CurrentAttackInfo = CurrentComboAsset->AttackInfo;
	
	// 攻撃AMを再生
	if (PlayerChar && CurrentAttackInfo.AttackMontage)
	{
		PlayerChar->PlayAnimMontage(CurrentAttackInfo.AttackMontage);
	}
}

// ------------------
// 入力時に呼ばれる関数
// ------------------
void UPlayerCombatComponent::PerformLightAttack()
{
	UAnimInstance* AnimInstance = OwnerChar->GetMesh() ? OwnerChar->GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	if (!PlayerChar) return;
	
	// ドッジ中と硬直中は攻撃出来ない	
	if (PlayerChar->GetCurrentPlayerState() == EPlayerState::Dodging || PlayerChar->GetCurrentPlayerState() == EPlayerState::PostRigid) return;
	
	// 攻撃をしていない時
	if (!AnimInstance->IsAnyMontagePlaying())		// アニメーションが再生されてない時
	{
		// スタート地点のアセットが登録されていなければなにもしない
		if (!StartComboAsset) return;
		// 現在のコンボに最初の技データをセット
		CurrentComboAsset = StartComboAsset;
		// 再生する
		if (CurrentComboAsset->AttackInfo.AttackMontage)
		{
			// データを最新のものにする
			CurrentAttackData = CurrentComboAsset;
			
			// 状態を遷移する
			if (PlayerChar)
			{
				PlayerChar->ChangePlayerState(EPlayerState::Attacking);
			}
			
			//AnimInstance->Montage_Play(CurrentComboAsset->AttackInfo.AttackMontage);
			ExecuteAttack();
			bCanComboNext = false;							// 1発目が始まったので、NotifyStateでオンにする
			QueuedAttack = EQueuedAttackType::None;			// 予約を初期化
		}
		return;
	}
	
	// 攻撃中かつ次のコンボ受付時間内の時
	if (CurrentComboAsset && bCanComboNext)
	{
		// 弱攻撃を予約（上書き）する
		QueuedAttack = EQueuedAttackType::Light;
	}
}

void UPlayerCombatComponent::PerformHeavyAttack()
{
	UAnimInstance* AnimInstance = OwnerChar->GetMesh() ? OwnerChar->GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	// 攻撃中かつ次のコンボ受付時間内の時
	if (CurrentComboAsset && bCanComboNext)
	{
		// 強攻撃を予約する（上書き）する
		QueuedAttack = EQueuedAttackType::Heavy;
	}
}

void UPlayerCombatComponent::PerformGuard()
{
	if (!PlayerChar || !GuardDataAsset) return;
	
	UAnimInstance* AnimInstance = PlayerChar->GetMesh() ? PlayerChar->GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	// 状態がIdle（止まってる/移動してる）の時以外はガード出来ない
	if (PlayerChar->GetCurrentPlayerState() != EPlayerState::Idle) return;
	
	// 状態をガードにする
	PlayerChar->ChangePlayerState(EPlayerState::Guarding);
	
	// ガード始めのアニメーションを再生
	if (UAnimMontage* Start = GuardDataAsset->GuardInfo.GuardStartMontage)
	{
		PlayerChar->PlayAnimMontage(Start);
	}
}

void UPlayerCombatComponent::ReleaseGuard()
{
	if (!PlayerChar || PlayerChar->GetCurrentPlayerState() != EPlayerState::Guarding) return;
	
	// 状態を戻す
	PlayerChar->ChangePlayerState(EPlayerState::Idle);
	
	// ガード終了のアニメーションを再生する
	if (UAnimMontage* End = GuardDataAsset->GuardInfo.GuardEndMontage)
	{
		PlayerChar->PlayAnimMontage(End);
	}
}

void UPlayerCombatComponent::PerformDodge()
{
	if (!OwnerChar || !PlayerChar) return;
	
	UAnimInstance* AnimInstance = OwnerChar->GetMesh() ? OwnerChar->GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	// 回避中なら読まない
	if (PlayerChar->GetCurrentPlayerState() == EPlayerState::Dodging) return;	
	// 硬直中はドッジ不可
	if (bIsPostRigid) return;
	
	// 攻撃中、その攻撃がキャンセルを許可しない攻撃の設定の場合は飛ばす
	if (AnimInstance->IsAnyMontagePlaying() && CurrentComboAsset)
	{
		bool bAllowByAsset = CurrentComboAsset->AttackInfo.bAllowDodgeCancel;
		if (!bAllowByAsset) return;
	}
	
	// ドッジデータを保持させる
	CurrentDodgeData = DodgeDataAsset;
	if (!CurrentDodgeData) return;				// ドッジアセットが無い場合は中断
	
	// 予約やコンボフラグをクリア
	QueuedAttack = EQueuedAttackType::None;
	bCanComboNext = false;
	CurrentComboAsset = nullptr;
	
	// プレイヤーが入力してるベクトルを取得（入力かなければプレイヤー正面）
	FVector DodgeDirection = OwnerChar->GetCharacterMovement()->GetLastInputVector();
	if (DodgeDirection.IsNearlyZero())
	{
		DodgeDirection = OwnerChar->GetActorForwardVector();
	}
	DodgeDirection.Z = 0.0f;		// 上下の傾きを除外
	DodgeDirection.Normalize();
	
	// 入力方向に向かせる
	OwnerChar->SetActorRotation(DodgeDirection.ToOrientationRotator());
	
	// ルートモーションの移動距離を数倍に伸ばす
	float DistanceScale = CurrentDodgeData->DodgeInfo.DodgeDistanceScale;
	OwnerChar->SetAnimRootMotionTranslationScale(DistanceScale);
	
	// ドッジアニメーションを再生
	UAnimMontage* SelectMontage = CurrentDodgeData->DodgeInfo.DodgeForwardMontage;
	if (!SelectMontage) return;
	
	// 状態を遷移する
	PlayerChar->ChangePlayerState(EPlayerState::Dodging);
	// 再生する
	PlayerChar->PlayAnimMontage(SelectMontage);
}

// -------------------
// AN, ANSに関する処理
// -------------------
void UPlayerCombatComponent::SetCanComboNext(bool bEnable)
{
	bCanComboNext = bEnable;
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("ComboWindow %s"), bEnable ? TEXT("コンボ受付時間") : TEXT("コンボ受付終了")));
}

void UPlayerCombatComponent::OnAttackEnd()
{
	UAnimInstance* AnimInstance = OwnerChar->GetMesh() ? OwnerChar->GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	UPlayerComboDataAsset* NextAsset = nullptr;
	
	// 予約をチェックして、次の攻撃アニメーションを決める
	if (QueuedAttack == EQueuedAttackType::Light)
	{
		NextAsset = CurrentComboAsset->AttackInfo.NextLightAttack;
	}
	else if (QueuedAttack == EQueuedAttackType::Heavy)
	{
		NextAsset = CurrentComboAsset->AttackInfo.NextHeavyAttack;
	}
	
	// 次のコンボデータがあれば再生
	if (NextAsset && NextAsset->AttackInfo.AttackMontage)
	{
		CurrentComboAsset = NextAsset;
		// データを最新のものに更新
		CurrentAttackData = CurrentComboAsset;
		
		//AnimInstance->Montage_Play(CurrentComboAsset->AttackInfo.AttackMontage);
		ExecuteAttack();
		bCanComboNext = false;
	}
	// 予約がない場合
	else
	{
		CurrentComboAsset = nullptr;
		if (PlayerChar)
		{
			PlayerChar->ChangePlayerState(EPlayerState::Idle);
		}
	}
	
	// 予約をリセット
	QueuedAttack = EQueuedAttackType::None;
}

void UPlayerCombatComponent::OnDodgeEnd()
{
	if (!CurrentDodgeData) return;
	
	// ルートモーション倍率を標準に戻す
	OwnerChar->SetAnimRootMotionTranslationScale(1.0f);
	
	StartPostRigid(CurrentDodgeData->DodgeInfo.PostDodgeDelay);
}

void UPlayerCombatComponent::StartPostRigid(float Duration)
{
	if (!PlayerChar) return;
	PlayerChar->ChangePlayerState(EPlayerState::PostRigid);
	bIsPostRigid = true;
	
	GetWorld()->GetTimerManager().SetTimer(
		RigidTimerHandle,
		this,
		&UPlayerCombatComponent::EndPostRigid,
		Duration,
		false
	);
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("硬直開始"));
}

void UPlayerCombatComponent::EndPostRigid()
{
	if (!PlayerChar) return;
	PlayerChar->ChangePlayerState(EPlayerState::Idle);
	bIsPostRigid = false;
	//CurrentAttackData = nullptr;
	CurrentDodgeData = nullptr;
	
	GetWorld()->GetTimerManager().ClearTimer(RigidTimerHandle);
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("硬直解除"));
}

void UPlayerCombatComponent::CancelDodge()
{
	if (!PlayerChar) return;
	
	// ルートモーション倍率を標準に戻す
	OwnerChar->SetAnimRootMotionTranslationScale(1.0f);
	
	// ドッジ後硬直のタイマーが動いていれば停止
	GetWorld()->GetTimerManager().ClearTimer(RigidTimerHandle);
	
	bIsPostRigid = false;
	CurrentDodgeData = nullptr;
	
	PlayerChar->ChangePlayerState(EPlayerState::Idle);
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("ドッジキャンセル！"));
}

bool UPlayerCombatComponent::PlayDeathMontage()
{
	if (!PlayerChar || !DeathDataAsset)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("そもそもPlayDeathMontageできてない"));
		return false;
	}
	
	// 死亡AMを取得
	UAnimMontage* Montage = DeathDataAsset->DeathInfo.DeathMontage;
	if (!Montage)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Montageをセットできてない"));
		return false;
	}
	
	UAnimInstance* AnimInstance = PlayerChar->GetMesh()->GetAnimInstance();
	if (!AnimInstance)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("AnimInstanceを取得出来てない"));
		return false;
	}
	
	// 再生
	PlayerChar->PlayAnimMontage(Montage);
	
	// デリゲートの設定
	FOnMontageEnded EndedDelegate;
	EndedDelegate.BindUObject(this, &UPlayerCombatComponent::OnDeathMontageEnded);
	AnimInstance->Montage_SetEndDelegate(EndedDelegate, Montage);
	
	return true;
}

void UPlayerCombatComponent::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("死亡AMが中断された！"));
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("死亡AM終了が呼ばれた"));
	
	OnDeathSequenceFinished.Broadcast();
}

// ----------------
// ロックオン関連
// ----------------
AActor* UPlayerCombatComponent::FindLockOnTarget()
{
	if (!PlayerChar || !GetWorld()) return nullptr;
	
	TArray<FOverlapResult> OverlapResults;
	
	// プレイヤーの位置を中心に検索する
	FVector SearchLocation = PlayerChar->GetActorLocation();
	FCollisionShape SearchSphere = FCollisionShape::MakeSphere(LockOnSearchRadius);		// 検索範囲を球体にする
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(PlayerChar);			// 自分を対象から除外
	
	bool bHit = GetWorld()->OverlapMultiByObjectType(
		OverlapResults,
		SearchLocation,
		FQuat::Identity,
		ECC_Pawn,
		SearchSphere,
		QueryParams
	);
	
	if (!bHit) return nullptr;
	
	AActor* NearestTarget = nullptr;
	float NearestDistance = FLT_MAX;		// 近い敵を検出するために、初期値を最大値にしておく
	
	// 検索結果を確認
	for (const FOverlapResult& Result : OverlapResults)
	{
		AActor* Actor = Result.GetActor();
		
		// 敵以外や敵が死んでる場合は対象にしない
		AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Actor);
		if (!Enemy || Enemy->IsDead()) continue;
		
		// プレイヤーとの距離を計算
		float Distance = FVector::Dist(PlayerChar->GetActorLocation(), Enemy->GetActorLocation());
		
		// 一番近い敵を保存
		if (Distance < NearestDistance)
		{
			NearestDistance = Distance;
			NearestTarget = Enemy;
		}
	}
	
	return NearestTarget;
}

void UPlayerCombatComponent::ToggleLockOn()
{
	// 既にロックオン中なら解除
	if (bIsLockedOn)
	{
		StopLockOn();
		return;
	}
	
	// ロックオンターゲットを検索
	AActor* Target = FindLockOnTarget();
	
	// ターゲットが見つからない場合は、何もしない
	if (!Target) return;
	
	// ロックオン開始
	StartLockOn(Target);
}

void UPlayerCombatComponent::StartLockOn(AActor* Target)
{
	if (!Target) return;
	
	LockOnTarget = Target;
	bIsLockedOn = true;
	
	// 通知する
	OnLockOnChanged.Broadcast(true);
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("ロックオン開始！"));
}

void UPlayerCombatComponent::StopLockOn()
{
	LockOnTarget.Reset();
	bIsLockedOn = false;
	
	// 通知する
	OnLockOnChanged.Broadcast(false);
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("ロックオン解除！"));
}
