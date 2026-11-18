// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_DecideNextAction.generated.h"

/**
 * プレイヤーのまわりを動くか攻撃をするかを決めるBTTask
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_DecideNextAction : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_DecideNextAction();
	
protected:
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
