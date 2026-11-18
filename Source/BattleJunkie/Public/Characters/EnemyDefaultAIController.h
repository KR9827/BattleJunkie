// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyBaseAIController.h"
#include "EnemyDefaultAIController.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AEnemyDefaultAIController : public AEnemyBaseAIController
{
	GENERATED_BODY()
	
protected:
	virtual void OnPossess(APawn* InPawn) override;
};
