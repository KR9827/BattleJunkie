// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_PlayAttack.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_PlayAttack : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_PlayAttack();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
