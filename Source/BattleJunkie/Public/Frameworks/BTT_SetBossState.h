// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_SetBossState.generated.h"

enum class EBossEnemyState : uint8;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_SetBossState : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_SetBossState();
	
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "State")
	EBossEnemyState BossEnemyState;
};
