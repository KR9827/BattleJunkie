// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTS_UpdateCombatInfo.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTS_UpdateCombatInfo : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTS_UpdateCombatInfo();
	
protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
