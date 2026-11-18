// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstance.generated.h"

UENUM(BlueprintType)
enum class EBattleResult : uint8 {
	None,
	Win,
	Lose
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, Category = "Battle")
	EBattleResult BattleResult;
};
