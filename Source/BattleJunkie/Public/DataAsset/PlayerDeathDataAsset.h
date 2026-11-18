#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerDeathDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FDeathInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Death")
	TObjectPtr<UAnimMontage> DeathMontage;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UPlayerDeathDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Death")
	FDeathInfo DeathInfo;
};
