// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SlimeGameMode.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API ASlimeGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	// BP側で実装できるイベント関数
	UFUNCTION(BlueprintImplementableEvent, Category = "Battle")
	void OnEnemyDeath();
};
