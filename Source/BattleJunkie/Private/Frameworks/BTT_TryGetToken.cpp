// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_TryGetToken.h"
#include "AIController.h"
#include "Characters/EnemyBaseAIController.h"
#include "Characters/EnemyCharacter.h"
#include "Components/EnemyBaseCombatComponent.h"
#include "_Core/EnemyCombatManagerSubsystem.h"

UBTT_TryGetToken::UBTT_TryGetToken()
{
	// BTのノード上に表示される名前
	NodeName = "Request Attack Token";
}

EBTNodeResult::Type UBTT_TryGetToken::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* MyController = OwnerComp.GetAIOwner();
	if (!MyController) return EBTNodeResult::Failed;
	
	AEnemyCharacter* EnemyChar = Cast<AEnemyCharacter>(MyController->GetPawn());
	if (!EnemyChar) return EBTNodeResult::Failed;
	
	AEnemyBaseAIController* AEIC = Cast<AEnemyBaseAIController>(MyController);
	if (!AEIC) return EBTNodeResult::Failed;
	
	UEnemyBaseCombatComponent* CombatComponent = Cast<UEnemyBaseCombatComponent>(EnemyChar->GetCombatComponent());
	if (!CombatComponent) return EBTNodeResult::Failed;
	
	// 攻撃権の申請
	UEnemyCombatManagerSubsystem* CombatManager = GetWorld()->GetSubsystem<UEnemyCombatManagerSubsystem>();
	if (!CombatManager) return EBTNodeResult::Failed;
	
	EEnemyAttackType Type = EnemyChar->GetEnemyAttackType();
	int32 MaxCount = CombatComponent->GetMaxAttackers();
	
	// 攻撃権の申請
	bool bGetToken = CombatManager->RequestAttackToken(Type, MaxCount);
	
	if (bGetToken)
	{
		// 攻撃権取得出来たら状態をAttackにする
		AEIC->ChangeEnemyState(EEnemyState::Attacking);
		
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
