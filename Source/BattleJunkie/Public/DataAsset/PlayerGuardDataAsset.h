// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerGuardDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FGuardInfo
{
	GENERATED_BODY()
	
	// ガード始め
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guard")
	TObjectPtr<UAnimMontage> GuardStartMontage;
	
	// ガード終わり
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guard")
	TObjectPtr<UAnimMontage> GuardEndMontage;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UPlayerGuardDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guard")
	FGuardInfo GuardInfo;
};
