// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/PlayerCharacter.h"
#include "Components/PlayerCombatComponent.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MotionWarpingComponent.h"
#include "Characters/MyPlayerController.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Frameworks/BattleGameUserSettings.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	// CombatComponentの生成
	PlayerCombatComponent = CreateDefaultSubobject<UPlayerCombatComponent>(TEXT("PlayerCombatComponent"));
	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
	
	/* スプリングアームの設定 */
	// スプリングアームを作成
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	// キャラクターのルートにアームの根本をくっつける
	CameraBoom->SetupAttachment(RootComponent);
	// コントローラーの向きに合わせる
	CameraBoom->bUsePawnControlRotation = true;
	
	/* カメラの設定 */
	// カメラを作成
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	// カメラをスプリングアームの先端に付ける
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	// カメラの位置は動かさない
	FollowCamera->bUsePawnControlRotation = false;
	
	/* カメラとプレイヤーの向きを分ける */
	// カメラの向きに合わせてプレイヤーの向きを動かさないようにする
	bUseControllerRotationYaw = false;
	// キャラクターが移動する方向に自動で向きを変える
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
	}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	OnDeath.AddDynamic(this, &APlayerCharacter::OnPlayerDeath);
}

UBaseCombatComponent* APlayerCharacter::GetCombatComponent() const
{
	return PlayerCombatComponent;
}

void APlayerCharacter::ChangePlayerState(EPlayerState NewState)
{
	if (CurrentPlayerState == NewState) return;
	
	CurrentPlayerState = NewState;
	
	// 移動速度や向き反映
	ApplyMovementByState(NewState);
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Player State Change：%s"), *UEnum::GetValueAsString(NewState)));
}

void APlayerCharacter::ApplyMovementByState(EPlayerState NewState)
{
	switch (NewState)
	{
	case EPlayerState::Idle:
		GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
		GetCharacterMovement()->bOrientRotationToMovement = true;		// 移動方向を向く
		bUseControllerRotationYaw = false;
		break;
		
	case EPlayerState::Guarding:
		GetCharacterMovement()->MaxWalkSpeed = GuardSpeed;
		GetCharacterMovement()->bOrientRotationToMovement = false;		// 移動方向を向かない
		bUseControllerRotationYaw = true;
		break;
		
	default:
		break;
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// InputComponentをEnhancedInputComponentにキャストする
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{	
		// MoveActionがセットされてたらMove関数を紐づける
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		}
		
		// LookActionがセットされてたらLook関数を紐づける
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
		}
		
		// ガードが押された瞬間にOnGuardStartedを呼ぶ
		if (GuardAction)
		{
			EnhancedInputComponent->BindAction(GuardAction, ETriggerEvent::Started, this, &APlayerCharacter::OnGuardStarted);
		}
		
		// ガードが離された瞬間にOnGuardReleasedを呼ぶ
		if (GuardAction)
		{
			EnhancedInputComponent->BindAction(GuardAction, ETriggerEvent::Completed, this, &APlayerCharacter::OnGuardReleased);
		}
		
		// ドッジが押された瞬間にOnDodgeを呼ぶ
		if (DodgeAction)
		{
			EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &APlayerCharacter::OnDodge);
		}
		
		// 弱攻撃が押された瞬間にOnLightAttackを呼ぶ
		if (LightAttackAction)
		{
			EnhancedInputComponent->BindAction(LightAttackAction, ETriggerEvent::Started, this, &APlayerCharacter::OnLightAttack);
		}
		
		// 強攻撃が押された瞬間にOnHeavyAttackを呼ぶ
		if (HeavyAttackAction)
		{
			EnhancedInputComponent->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &APlayerCharacter::OnHeavyAttack);
		}
		
		// ロックオンが押された瞬間にOnLockOnを呼ぶ
		if (LockOnAction)
		{
			EnhancedInputComponent->BindAction(LockOnAction, ETriggerEvent::Started, this, &APlayerCharacter::OnLockOn);
		}
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{	
	// 入力をX、Yの2次元ベクトルで受け取る
	FVector2D MovementVector = Value.Get<FVector2D>();
	
	if (Controller)
	{
		// カメラの現在の向きを取得
		const FRotator Rotation = Controller->GetControlRotation();
		// 地面と平行に動かすために左右回転だけにする
		const FRotator YawRotation(0, Rotation.Yaw, 0);
	
		// カメラの向きを基準に、前と右を計算
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		// 変数に入力方向を入れる
		MoveInput = (ForwardDirection * MovementVector.Y) + (RightDirection * MovementVector.X);
		MoveInput.Z = 0.0f;
		MoveInput.Normalize();
		
		// Idle状態もしくはGuard状態以外は動かない
    	if (CurrentPlayerState != EPlayerState::Idle && CurrentPlayerState != EPlayerState::Guarding) return;
		
		// キャラの移動
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
	
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	// ロックオン中はカメラ操作を受け付けない
	if (PlayerCombatComponent && PlayerCombatComponent->IsLockedOn()) return;
	
	// マウスの移動量を受け取る
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	float Sensitivity = 1.0f;
	if (UBattleGameUserSettings* S = UBattleGameUserSettings::Get())
	{
		Sensitivity = S->GetCameraSensitivity();
	}
	float Scale = CameraRotationSpeed * Sensitivity;
	
	if (Controller)
	{
		// コントローラーに回転の入力を直接流し込む
		AddControllerYawInput(LookAxisVector.X * Scale);
		AddControllerPitchInput(LookAxisVector.Y * -Scale);
	}
}

void APlayerCharacter::UpdateLockOnCamera(AActor* Target, float DeltaTime)
{
	if (!Target || !Controller || !FollowCamera) return;
	
	// 敵の注視位置(一旦オフセットを直書き)
	FVector TargetLocation = Target->GetActorLocation() + FVector(0.0f, 0.0f, 100.0f);
	
	// カメラ位置
	FVector CameraLocation = FollowCamera->GetComponentLocation();
	
	// 敵を見るための回転
	FRotator TargetRotation = (TargetLocation - CameraLocation).Rotation();
	TargetRotation.Roll = 0.0f;													// Rollは使用しない
	
	// 今のカメラ回転
	FRotator CurrentRotation = Controller->GetControlRotation();
	
	// 滑らかに補間
	FRotator NewRotation = FMath::RInterpTo(
		CurrentRotation,
		TargetRotation,
		DeltaTime,
		5.0f
	);
	
	// 反映する
	Controller->SetControlRotation(NewRotation);
}

void APlayerCharacter::OnGuardStarted()
{
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->PerformGuard();
	}
}

void APlayerCharacter::OnGuardReleased()
{
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->ReleaseGuard();
	}
}

void APlayerCharacter::OnDodge()
{
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->PerformDodge();
	}
}

void APlayerCharacter::OnLightAttack()
{
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->PerformLightAttack();
	}
}

void APlayerCharacter::OnHeavyAttack()
{
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->PerformHeavyAttack();
	}
}

void APlayerCharacter::OnLockOn()
{
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->ToggleLockOn();
	}
}

void APlayerCharacter::OnPlayerDeath()
{
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("OnPlayerDeathが呼ばれた"));
	
	// 状態を死亡にする
	ChangePlayerState(EPlayerState::Dead);
	
	// プレイヤーの操作を無効にする
	if (AMyPlayerController* PC = Cast<AMyPlayerController>(GetController()))
	{
		DisableInput(PC);
	}
	
	// 移動を停止
	GetCharacterMovement()->StopMovementImmediately();		// 移動速度を停止
	GetCharacterMovement()->DisableMovement();				// 移動を無効化する
	
	// 当たり判定を消す
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	// 死亡演出
	UPlayerCombatComponent* CombatComp = Cast<UPlayerCombatComponent>(GetCombatComponent());
	if (CombatComp && CombatComp->PlayDeathMontage())
	{
		CombatComp->OnDeathSequenceFinished.AddUObject(this, &APlayerCharacter::OnDeathMontageFinished);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("PlayerCombatComponentを取得できてないか、死亡AMを再生できてない"));
		//Destroy();
	}
}

void APlayerCharacter::OnDeathMontageFinished()
{
	//Destroy();
}

void APlayerCharacter::DeathPoseCaptured()
{
	OnDeathPoseCaptured.Broadcast();
}