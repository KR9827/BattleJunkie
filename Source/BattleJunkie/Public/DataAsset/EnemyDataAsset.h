#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Animation/AnimMontage.h"
#include "EnemyDataAsset.generated.h"


USTRUCT(BlueprintType)
struct FEnemyAnimData
{
	GENERATED_BODY()
	
	// 攻撃アニメーション
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Attack")
	TArray<UAnimMontage*> AttackMontages;
	
	// 被ダメアニメーション
	// 右からの攻撃
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Hit")
	UAnimMontage* HitRightMontage = nullptr;
	// 左からの攻撃
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Hit")
	UAnimMontage* HitLeftMontage = nullptr;	
	// 前からの攻撃
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Hit")
	UAnimMontage* HitFrontMontage = nullptr;
	
	// 死亡アニメーション
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Death")
	UAnimMontage* DeathMontage = nullptr;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	FEnemyAnimData AnimData;
};
