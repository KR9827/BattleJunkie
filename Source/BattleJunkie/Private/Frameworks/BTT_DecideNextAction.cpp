// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_DecideNextAction.h"

#include "Characters/EnemyBossAIController.h"

UBTT_DecideNextAction::UBTT_DecideNextAction()
{
	NodeName = "Decide Next Action";
}

EBTNodeResult::Type UBTT_DecideNextAction::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AEnemyBossAIController* BossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (BossAIController)
	{
		BossAIController->DecideNextAction();
		
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
