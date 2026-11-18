#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerDodgeDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FDodgeInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	UAnimMontage* DodgeForwardMontage;									// 前向きのドッジAM
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	UAnimMontage* DodgeBackMontage;										// 後ろ向きのドッジAM
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	UAnimMontage* DodgeLeftMontage;										// 左向きのドッジAM
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	UAnimMontage* DodgeRightMontage;									// 右向きのドッジAM
	
	// 硬直時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	float PostDodgeDelay = 0.1f;
	
	// ルートモーションによる移動距離の倍率
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	float DodgeDistanceScale = 1.5f;
	
	// 旋回スピード
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	float DodgeRotationSpeed = 10.0f;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UPlayerDodgeDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	FDodgeInfo DodgeInfo;
};
