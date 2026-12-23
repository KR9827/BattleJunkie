#include "Characters/PlayerAnimInstance.h"
#include "KismetAnimationLibrary.h"
#include "Characters/PlayerCharacter.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UPlayerAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
	
	ACharacter* Owner = Cast<ACharacter>(GetOwningActor());
	if (!Owner) return;
	
	APlayerCharacter* Player = Cast<APlayerCharacter>(Owner);
	if (!Player) return;
	
	Player->OnDeathPoseCaptured.AddDynamic(this, &UPlayerAnimInstance::HandleDeathPoseCaptured);
	
	bDeathPoseCaptured = false;
}

void UPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	// このABPをもっているキャラを取得
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwningActor());
	if (!OwnerCharacter) return;
	
	// このABPをもってるキャラのMoveComponentを取得
	UCharacterMovementComponent* MoveComp = OwnerCharacter->GetCharacterMovement();
	if (!MoveComp) return;
	
	// 速度を計算し保存する
	FVector Velocity = OwnerCharacter->GetVelocity();
	GroundSpeed = Velocity.Size2D();					// VectorLengthXYと同じ
	
	// 速度が0より大きいかつ地面を移動している時、trueになる
	bShouldMove = (GroundSpeed > MoveThreshold) && OwnerCharacter->GetCharacterMovement()->GetCurrentAcceleration().Size() > 0.0f;
	
	// 移動方向の計算（-180～180）
	float RawDirection = UKismetAnimationLibrary::CalculateDirection(Velocity, OwnerCharacter->GetActorRotation());
	
	// キャラクターを常に進行方向に向ける場合
	if (MoveComp->bOrientRotationToMovement)
	{
		// 真後ろへの移動によるチラつき防止（UE標準のABPの内容）
		Direction = FMath::Clamp(RawDirection, -45.0f, 45.0f);
	}
	// ロックオン時の移動の場合（進行方向と向きが別の場合）
	else
	{
		Direction = RawDirection;
	}
	
	// plyaerを取得
	APlayerCharacter* PlayerChar = Cast<APlayerCharacter>(OwnerCharacter);
	if (!PlayerChar)
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Red, TEXT("PlayerAnimInstanceで、Playerを取得出来てない"));
		return;
	}
	
	// プレイヤーの状態がガード中かどうかをチェック
	bIsGuard = (PlayerChar->GetCurrentPlayerState() == EPlayerState::Guarding);
}

void UPlayerAnimInstance::HandleDeathPoseCaptured()
{
	if (bDeathPoseCaptured) return;
	
	bDeathPoseCaptured = true;
}