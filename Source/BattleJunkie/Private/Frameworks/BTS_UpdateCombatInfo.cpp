// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTS_UpdateCombatInfo.h"

#include "Characters/EnemyBossAIController.h"

UBTS_UpdateCombatInfo::UBTS_UpdateCombatInfo()
{
	// 0.2秒おきに自動で実行されるように間隔を設定
	Interval = 0.2f;
	RandomDeviation = 0.05f;				// 処理負荷を分散するおまじない
}

void UBTS_UpdateCombatInfo::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	AEnemyBossAIController* BossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (!BossAIController) return;
	
	BossAIController->UpdateDistance();
}
