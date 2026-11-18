#include "Characters/MyCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAsset/PlayerComboDataAsset.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Frameworks/MyGameInstance.h"
#include "DataAsset/PlayerDodgeDataAsset.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
AMyCharacter::AMyCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	//PrimaryActorTick.bCanEverTick = true;

	/** スプリングアームの設定 */
	// スプリングアームを作成
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	// キャラクターのルート(カプセル)にアームの根本をくっつける
	CameraBoom->SetupAttachment(RootComponent);
	// コントローラーのの向きにあわせる
	CameraBoom->bUsePawnControlRotation = true;
	
	/** カメラの設定 */
	// カメラを作成
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	// カメラをスプリングアームの先端につける
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	// カメラは動かさない
	FollowCamera->bUsePawnControlRotation = false;
	
	/** カメラとプレイヤーの向きを別にする */
	// カメラの動きに合わせてプレイヤーの向きを回さないようにする
	bUseControllerRotationYaw = false;
	// キャラクターが移動する方向に自動で向きを変える
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
	}
}

// Called when the game starts or when spawned
void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentHP = MaxHP;
}

// Called every frame
void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// InputComponentをEnhancedInputComponentにキャストする
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{	
		// MoveActionがセットされてたらMove関数を紐づける
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyCharacter::Move);
		}
		
		// LookActionがセットされてたらLook関数を紐づける
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);
		}
		
		// 弱攻撃が押された瞬間にOnLightAttackを呼ぶ
		if (LightAttackAction)
		{
			EnhancedInputComponent->BindAction(LightAttackAction, ETriggerEvent::Started, this, &AMyCharacter::OnLightAttack);
		}
		
		// 強攻撃が押された瞬間にOnHeavyAttackを呼ぶ
		if (HeavyAttackAction)
		{
			EnhancedInputComponent->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &AMyCharacter::OnHeavyAttack);
		}
		
		// ドッジが押された瞬間にOnDodgeを呼ぶ
		if (DodgeAction)
		{
			EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &AMyCharacter::OnDodge);
		}
	}
}

// ---------------------
// AN, ANSに関する処理
// ---------------------
void AMyCharacter::SetCanComboNext(bool bEnable)
{
	bCanComboNext = bEnable;
	
	UE_LOG(LogTemp, Warning, TEXT("ComboWindow %s"), bEnable ? TEXT("Open") : TEXT("Close"));
	
	// 窓が開閉する時のエフェクトの処理とかかいてもいい
}

void AMyCharacter::OnAttackEnd()
{	
	UE_LOG(LogTemp, Warning,
TEXT("TryComboTransition : %s"),
*GetNameSafe(CurrentComboAsset));
	
	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	UPlayerComboDataAsset* NextAsset = nullptr;
	
	// 予約をチェックして次の攻撃アニメーションを決める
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
		
		// データを最新のものにする
		CurrentAttackData = CurrentComboAsset;		
		
		AnimInstance->Montage_Play(CurrentComboAsset->AttackInfo.AttackMontage);
		bCanComboNext = false;
	}
	// 予約がない場合
	else
	{
		StartPostRigid(CurrentComboAsset->AttackInfo.PostAttackDelay);		
		CurrentComboAsset = nullptr;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("CurrentComboAsset = %s"), *GetNameSafe(CurrentComboAsset));
	UE_LOG(LogTemp, Warning, TEXT("QueuedAttack = %d"), (int32)QueuedAttack);
	UE_LOG(LogTemp, Warning, TEXT("NextAsset = %s"), *GetNameSafe(NextAsset));	
	
	// 予約をリセット
	QueuedAttack = EQueuedAttackType::None;
}

void AMyCharacter::SetAttackFlyingMode(bool bEnable)
{
	if (!GetCharacterMovement()) return;
	
	if (bEnable)
	{
		GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	}
	else
	{
		GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	}
}

void AMyCharacter::OnDodgeEnd()
{
	if (!CurrentDodgeData) return;
	
	StartPostRigid(CurrentDodgeData->DodgeInfo.PostDodgeDelay);
}

void AMyCharacter::StartPostRigid(float Duration)
{
	// 硬直開始
	bIsPostRigid = true;
	
	GetWorld()->GetTimerManager().SetTimer(
		RigidTimerHandle,
		this,
		&AMyCharacter::EndPostRigid,
		Duration,
		false
	);
}

void AMyCharacter::EndPostRigid()
{
	bIsPostRigid = false;
	CurrentAttackData = nullptr;
	CurrentDodgeData = nullptr;
	
	GetWorld()->GetTimerManager().ClearTimer(RigidTimerHandle);
}

void AMyCharacter::StartAttackWindow(FName SocketName)
{
	CurrentTackleSocket = SocketName;
	
	// メッシュとソケットが有効かチェックして初期位置を記憶
	if (GetMesh() && !CurrentTackleSocket.IsNone())
	{
		PrevLocation = GetMesh()->GetSocketLocation(CurrentTackleSocket);
	}
	else
	{
		PrevLocation = GetActorLocation();		// 保険でルート座標を入れる
	}
	
	// 重複ヒット防止リストをクリア
	AlreadyHitActors.Empty();
}

void AMyCharacter::TickAttackWindow(EAttackHitType HitType, float Radius, float HalfHeight)
{
	switch (HitType)
	{
	case EAttackHitType::Tackle:
		TackleAttack(Radius, HalfHeight);
		break;
		
	case EAttackHitType::Spine:
		SpineAttack(Radius, HalfHeight);
		break;
	}
}

void AMyCharacter::EndAttackWindow()
{
	AlreadyHitActors.Empty();
	CurrentTackleSocket = NAME_None;
}

void AMyCharacter::TackleAttack(float Radius, float HalfHeight)
{
	if (!GetMesh() || CurrentTackleSocket.IsNone()) return;
	
	// 今のフレームの最新座標を取得
	FVector CurrentLocation = GetMesh()->GetSocketLocation(CurrentTackleSocket);
	
	// キャラクターの向きに合わせて縦長にカプセルを回転
	FQuat CapsuleRotation = GetActorQuat() * FQuat(FRotator(90.0f, 0.0f, 0.0f));
	
	// トレースの設定
	TArray<FHitResult> OutHits;			// 誰にどの位置で当たったかをまとめる
	
	// C++の物理用カプセル形状を作成
	FCollisionShape CollisionShape = FCollisionShape::MakeCapsule(Radius, HalfHeight);
	
	FCollisionQueryParams QueryParams;		// 無視する変数
	QueryParams.AddIgnoredActor(this);		// 自分は無視（これがないとカプセルが自分にヒットして自爆する）
	
	// カプセルスウィープを実行
	bool bHit = GetWorld()->SweepMultiByChannel(
		OutHits,
		PrevLocation,
		CurrentLocation,
		CapsuleRotation,			// 計算した回転
		ECC_Pawn,					// 衝突判定の基準：生き物
		CollisionShape,
		QueryParams
	);
	
	// デバを表示
	DrawDebugCapsule(GetWorld(), CurrentLocation, HalfHeight, Radius, CapsuleRotation, FColor::Yellow, false, 0.0f, 0, 1.0f);
	
	// ヒットした敵への処理
	if (bHit)
	{		
		for (const FHitResult& Hit : OutHits)
		{
			AActor* HitActor = Hit.GetActor();
			
			// 有効なアクターかつ、まだ攻撃を食らってないとき
			if (HitActor && HitActor->IsA<APawn>() && !AlreadyHitActors.Contains(HitActor))
			{
				ApplyDamageToTarget(HitActor);
			}			
		}
	}
	// 今のフレームを1フレーム前の位置に保存
	PrevLocation = CurrentLocation;
}

void AMyCharacter::SpineAttack(float Radius, float HalfHeight)
{
	if (!GetMesh()) return;
	
	// 今の自分の位置を取得
	FVector CurrentLocation = GetActorLocation();
	
	// 縦向きのカプセルを作る
	FCollisionShape CollisionShape = FCollisionShape::MakeCapsule(Radius, HalfHeight);
	
	// 重なりを検知する
	TArray<FOverlapResult> OutHits;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);		// 自分を除く
	
	// 範囲内のPawnをスキャン
	bool bHit = GetWorld()->OverlapMultiByChannel(
		OutHits,
		CurrentLocation,
		FQuat::Identity,			// 回転はなし
		ECC_Pawn,
		CollisionShape,
		QueryParams
	);
	
	// デバ用にカプセルを表示
	DrawDebugCapsule(GetWorld(), CurrentLocation, HalfHeight, Radius, FQuat::Identity, FColor::Yellow, false, 0.0f, 0, 1.0f);
	
	// ヒットした敵にダメージ
	if (bHit)
	{
		for (const FOverlapResult& Hit : OutHits)
		{
			AActor* HitActor = Hit.GetActor();
			
			// 有効なアクターかつ、まだ攻撃を食らってないとき
			if (HitActor && HitActor->IsA<APawn>() && !AlreadyHitActors.Contains(HitActor))
			{
				ApplyDamageToTarget(HitActor);
			}			
		}
	}
}

void AMyCharacter::ApplyDamageToTarget(AActor* Target)
{
	if (!Target) return;
	
	//【デバッグ用】名簿に登録されてダメージを送る瞬間に、緑の文字で敵の名前を出す
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("Hit! ダメージ送信 → : %s"), *Target->GetName()));
				
	// リストに登録
	AlreadyHitActors.Add(Target);
				
	// DAからダメージの数値を取得
	float DamageAmount = CurrentComboAsset->AttackInfo.Damage;
				
	// ダメージ伝達（王道、TakeDamageイベントを発生させる）
	UGameplayStatics::ApplyDamage(
		Target,
		DamageAmount,
		GetController(),
		this,
		UDamageType::StaticClass()
	);
}

void AMyCharacter::StompAttack(float Radius, float HeightLimit)
{
	// まず中身を空にする
	AlreadyHitActors.Empty();
	
	FVector StompLocation = GetActorLocation();
	FCollisionShape CollisionShape = FCollisionShape::MakeSphere(Radius);
	
	TArray<FOverlapResult> OutHits;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	
	// 球でスキャン
	bool bHit = GetWorld()->OverlapMultiByChannel(
		OutHits,
		StompLocation,
		FQuat::Identity,
		ECC_Pawn,
		CollisionShape,
		QueryParams
	);
	
	// デバとして球を表示
	// 元の球体（最大射程距離）を「薄いオレンジ」で描画
	DrawDebugSphere(GetWorld(), StompLocation, Radius, 16, FColor::Orange, false, 0.5f, 0, 0.5f);

	//【新設】実際にダメージが届く高さを「緑色の円柱」で重ねて描画！
	// 半径は同じRadius、高さの半分（HalfHeight）にHeightLimitを入れます
	
	DrawDebugCylinder(
		GetWorld(), 
		StompLocation + FVector(0, 0, HeightLimit), // 円柱のてっぺんの位置
		StompLocation - FVector(0, 0, HeightLimit), // 円柱の底の位置
		Radius, 
		16, 
		FColor::Green, 
		false, 
		0.5f, 
		0, 
		1.5f // 線を少し太めにして見やすくする
	);
	
	// 当たったキャラがしての高さ以下ならダメージを与える
	if (bHit)
	{
		for (const FOverlapResult& Hit : OutHits)
		{
			AActor* HitActor = Hit.GetActor();
			if (!HitActor || !HitActor->IsA<APawn>()) continue;
			
			// 検知した敵と自分の高さの差を計算
			float HeightDiff = FMath::Abs(HitActor->GetActorLocation().Z - StompLocation.Z);
			// 指定した高さより上の時は攻撃を当たってないことにする
			if (HeightDiff > HeightLimit) continue;
			
			// (念のため)まだ攻撃当たってない判定の敵にダメージを与える
			if (!AlreadyHitActors.Contains(HitActor))
			{
				ApplyDamageToTarget(HitActor);
			}
		}
	}
}

// ------------------
// キー入力による処理
// ------------------
void AMyCharacter::Move(const FInputActionValue& Value)
{
	// AM再生中は移動操作を受け付けない
	//if (GetMesh()->GetAnimInstance()->IsAnyMontagePlaying()) return;
	
	// 硬直中は動かない
	if (bIsPostRigid) return;
	
	// キーボードやスティックの入力をX, Yの2次元ベクトルで受け取る
	FVector2D MovementVector = Value.Get<FVector2D>();
	
	if (Controller)
	{
		// カメラの現在の向きを取得
		const FRotator Rotation = Controller->GetControlRotation();
		// 地面と平行に動かすために左右回転（ヨー）だけにする
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		
		// カメラの向きを基準に、前と右を計算
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		// 攻撃中は横方向だけ受け付ける
		if (AnimInstance && AnimInstance->IsAnyMontagePlaying())
		{
			AddMovementInput(RightDirection, MovementVector.X);
			return;
		}
		
		// キャラクターの移動
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AMyCharacter::Look(const FInputActionValue& Value)
{
	// マウスの移動量を受け取る
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	if (Controller != nullptr)
	{
		// コントローラーに回転の入力を直接流し込む
		AddControllerYawInput(LookAxisVector.X * CameraRotationSpeed);
		AddControllerPitchInput(LookAxisVector.Y * CameraRotationSpeed);		
	}
}

void AMyCharacter::OnLightAttack()
{
	UE_LOG(LogTemp, Warning,
		TEXT("LightInput Current=%s CanNext=%d"),
		*GetNameSafe(CurrentComboAsset),
		bCanComboNext);
	
	// 硬直中は動かない
	if (bIsPostRigid) return;
	
	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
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
			
			AnimInstance->Montage_Play(CurrentComboAsset->AttackInfo.AttackMontage);
			bCanComboNext = false;							// 1発目が始まったので、NotifyStateでオンにする
			QueuedAttack = EQueuedAttackType::None;			// 予約を初期化
		}
		return;
	}
	
	// 攻撃中かつ次のコンボ受付時間内の時
	if (CurrentComboAsset && bCanComboNext)
	{
		UE_LOG(LogTemp, Warning, TEXT("Reserve Light : %s"), *GetNameSafe(CurrentComboAsset));
		
		// 弱攻撃を予約（上書き）する
		QueuedAttack = EQueuedAttackType::Light;
	}
}

void AMyCharacter::OnHeavyAttack()
{
	// 硬直中は動かない
	if (bIsPostRigid) return;
	
	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return;
	
	// 攻撃中かつ次のコンボ受付時間内の時
	if (CurrentComboAsset && bCanComboNext)
	{
		// 強攻撃を予約する（上書き）する
		QueuedAttack = EQueuedAttackType::Heavy;
	}
}

void AMyCharacter::OnDodge()
{
	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance || !DodgeDataAsset) return;
	
	// 連打による無限ドッジを防ぐ
	//if (AnimInstance->Montage_IsPlaying(DodgeMontage)) return;
	
	// 攻撃中で、攻撃キャンセルを許可しない設定の攻撃だった時
	if (AnimInstance->IsAnyMontagePlaying() && CurrentComboAsset)
	{
		bool bAllowByAsset = CurrentComboAsset->AttackInfo.bAllowDodgeCancel;
		
		if (!bAllowByAsset || !bCanDodgeCancel) return;
	}
	
	// 予約やコンボフラグをクリア
	QueuedAttack = EQueuedAttackType::None;
	bCanComboNext = false;
	CurrentComboAsset = nullptr;
	
	// プレイヤーが入力してるベクトルを取得
	FVector LastInput = GetCharacterMovement()->GetLastInputVector();
	
	// キーがどこにも倒されてなければ正面にドッジ
	float DodgeDirection = 0.0f;
	
	// キーがどこかに倒されてる時
	UAnimMontage* SelectMontage = nullptr;
	if (!LastInput.IsNearlyZero())
	{
		// ロックオンしてない時
		// キー入力されていたら、前方向にドッジ
		SelectMontage = DodgeDataAsset->DodgeInfo.DodgeForwardMontage;	
		// ドッジした瞬間に、入力された方向へ向く
		SetActorRotation(LastInput.ToOrientationRotator());
		
		// キャラクターの今のワールドの角度を取得
		//FRotator CurrentRotation = GetActorRotation();		
		// 自分から見た角度に変換して渡す
		//DodgeDirection = UKismetAnimationLibrary::CalculateDirection(LastInput, CurrentRotation);
	}
	else
	{
		SelectMontage = DodgeDataAsset->DodgeInfo.DodgeBackMontage;
	}
	
	// === 後でロックオンを追加した時に使うから取っておく ===
	{
	// 方向判定
	//if (DodgeDirection > -45.0f && DodgeDirection < 45.0f)
	//{
	//	DodgeType = EDodgeDirection::Forward;
	//}
	//else if (DodgeDirection >= 45.0f && DodgeDirection <= 135.0f)
	//{
	//	DodgeType = EDodgeDirection::Right;
	//}
	//else if (DodgeDirection >= -135.0f && DodgeDirection <= -45.0f)
	//{
	//	DodgeType = EDodgeDirection::Left;
	//}
	//else
	//{
	//	DodgeType = EDodgeDirection::Back;
	//}
	
	// 方向に応じたAMを選択	
	//switch (DodgeType)
	//{
	//case EDodgeDirection::Forward:
	//	SelectMontage = DodgeDataAsset->DodgeInfo.DodgeForwardMontage;
	//	break;
	//	
	//case EDodgeDirection::Back:
	//	SelectMontage = DodgeDataAsset->DodgeInfo.DodgeBackMontage;
	//	break;
	//	
	//case EDodgeDirection::Left:
	//	SelectMontage = DodgeDataAsset->DodgeInfo.DodgeLeftMontage;
	//	break;
	//	
	//case EDodgeDirection::Right:
	//	SelectMontage = DodgeDataAsset->DodgeInfo.DodgeRightMontage;
	//	break;
	//}
	}
	
	// ドッジアニメーションを再生
	if (SelectMontage)
	{		
		// すでに再生中なら拒否（連打による無限ドッジを防ぐ）
		if (AnimInstance->Montage_IsPlaying(SelectMontage)) return;
		
		// データを最新のものにする
		CurrentDodgeData = DodgeDataAsset;
		
		AnimInstance->Montage_Play(SelectMontage);
	}
}

// ----------------
//     戦闘系
// ----------------
float AMyCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	CurrentHP = FMath::Clamp(CurrentHP - DamageAmount, 0.0f, MaxHP);
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("Player Take Damage, CurrentHP：%f"), CurrentHP));
	
	if (CurrentHP <= 0.0f)
	{		
		UMyGameInstance* GI = Cast<UMyGameInstance>(GetGameInstance());
		if (GI)
		{
			GI->BattleResult = EBattleResult::Lose; // 結果を保存
			UGameplayStatics::OpenLevel(this, FName("Result")); // レベル遷移
		}
		
		Destroy();
	}
	
	return DamageAmount;
}
