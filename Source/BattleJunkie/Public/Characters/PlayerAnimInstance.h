#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:	
	// 毎フレーム呼ばれる関数（ABPのUpdateAnimationと同じ）
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
protected:
	/* ABP側で読み取り専用として使える変数 */
	// 動くべきか判断するフラグ
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bShouldMove = false;		
	
	// ドッジする方向
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float CurrentDodgeDirection = 0.0f;										
	
	// 地上での移動速度
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float GroundSpeed = 0.0f;
	
	// キャラクターに対する移動角度　
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float Direction = 0.0f;
	
	// 待機と移動のアニメーションを切り替える境目の速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MoveThreshold = 3.0f;
};
