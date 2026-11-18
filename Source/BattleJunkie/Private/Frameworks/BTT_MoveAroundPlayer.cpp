// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_MoveAroundPlayer.h"
#include "Characters/EnemyBossAIController.h"

UBTT_MoveAroundPlayer::UBTT_MoveAroundPlayer()
{
	NodeName = "Move Around Player";
}

EBTNodeResult::Type UBTT_MoveAroundPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AEnemyBossAIController* EnemyBossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (EnemyBossAIController)
	{
		EnemyBossAIController->MoveAroundPlayer();
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
