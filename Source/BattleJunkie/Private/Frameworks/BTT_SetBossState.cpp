// Fill out your copyright notice in the Description page of Project Settings.

#include "Frameworks/BTT_SetBossState.h"
#include "Characters/EnemyBossAIController.h"
#include "Enum/EnemyTypes.h"

UBTT_SetBossState::UBTT_SetBossState()
{
	NodeName = "Set Boss State";
}

EBTNodeResult::Type UBTT_SetBossState::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AEnemyBossAIController* EnemyBossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (EnemyBossAIController)
	{
		// ボス敵の状態を遷移する
		EnemyBossAIController->ChangeBossState(BossEnemyState);
		
		// デバログ
		FString BossStateName = UEnum::GetValueAsString(BossEnemyState);
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, FString::Printf(TEXT("BTでの遷移　State Changed to: %s"), *BossStateName));
			
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
