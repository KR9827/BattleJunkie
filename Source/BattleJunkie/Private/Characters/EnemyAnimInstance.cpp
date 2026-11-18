// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyAnimInstance.h"
#include "KismetAnimationLibrary.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UEnemyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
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
	bShouldMove = (GroundSpeed > MoveThreshold);
	
	// 移動方向の計算（-180～180）
	float RawDirection = UKismetAnimationLibrary::CalculateDirection(Velocity, OwnerCharacter->GetActorRotation());
	
	Direction = RawDirection;
	
	// キャラクターを常に進行方向に向ける場合
	if (MoveComp->bOrientRotationToMovement)
	{
		// 真後ろへの移動によるチラつき防止（UE標準のABPの内容）
		Direction = FMath::Clamp(RawDirection, -45.0f, 45.0f);
	}
}
