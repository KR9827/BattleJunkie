// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_PlayAttack.h"
#include "AIController.h"
#include "Characters/EnemyCharacter.h"

UBTT_PlayAttack::UBTT_PlayAttack()
{
	NodeName = "Play Attack";
}

EBTNodeResult::Type UBTT_PlayAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* MyController = OwnerComp.GetAIOwner();
	if (!MyController) return EBTNodeResult::Failed;

	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(MyController->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;

	// 指定範囲内に入ったら攻撃
	//Enemy->PlayAttackMontage();
	
	return EBTNodeResult::Succeeded;
}
