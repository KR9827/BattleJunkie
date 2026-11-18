// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyDefaultAIController.h"
#include "Characters/EnemyCharacter.h"
#include "Components/EnemyBaseCombatComponent.h"

void AEnemyDefaultAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	EnemyBaseCombatComponent = Cast<UEnemyBaseCombatComponent>(EnemyChar->GetCombatComponent());
	if (EnemyBaseCombatComponent)
	{
		// 敵キャラクター側が持っている固有のMin/Maxを使って、この個体の距離をランダム決定！
		CombatRange = FMath::FRandRange(EnemyBaseCombatComponent->GetCombatRangeMin(), EnemyBaseCombatComponent->GetCombatRangeMax());
	}
}
