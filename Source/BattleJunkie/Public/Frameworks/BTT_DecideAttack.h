// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_DecideAttack.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_DecideAttack : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_DecideAttack();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
