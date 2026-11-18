// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify/AN_SpawnGolemRock.h"

#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"

void UAN_SpawnGolemRock::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!MeshComp || !MeshComp->GetOwner()) return;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MeshComp->GetOwner());
	if (!Boss) return;
	
	UEnemyGolemCombatComponent* GolemCombatComponent = Cast<UEnemyGolemCombatComponent>(Boss->GetCombatComponent());
	if (!GolemCombatComponent) return;
	
	GolemCombatComponent->SpawnRock();
}
