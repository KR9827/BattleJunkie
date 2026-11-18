#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerHitReactDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FHitReactInfo
{
	GENERATED_BODY()
	
	// 前からの被弾
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> HitReactForwardMontage;
	
	// 後ろからの被弾
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> HitReactBackMontage;
	
	// 右からの被弾
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> HitReactRightMontage;
	
	// 左からの被弾　
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HitReact")
	TObjectPtr<UAnimMontage> HitReactLeftMontage;
};

UCLASS()
class UPlayerHitReactDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HitReact")
	FHitReactInfo HitReactInfo;
	
};
