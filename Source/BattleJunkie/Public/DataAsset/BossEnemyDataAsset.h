#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BossEnemyDataAsset.generated.h"

class UAnimMontage;

USTRUCT(BlueprintType)
struct FBossEnemyReactionInfo
{
	GENERATED_BODY()
	
	// よろけAM
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|HitReaction")
	TObjectPtr<UAnimMontage> StaggerMontage;
	
	// スタンAM
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Stun")
	TObjectPtr<UAnimMontage> StunMontage;
	// スタン時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Stun")
	float StunTime;
	
	// 死亡AM
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Death")
	TObjectPtr<UAnimMontage> DeathMontage;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBossEnemyDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	FBossEnemyReactionInfo ReactionInfo;
};