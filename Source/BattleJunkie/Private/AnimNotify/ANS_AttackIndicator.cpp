// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify/ANS_AttackIndicator.h"

#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"

void UANS_AttackIndicator::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (!MeshComp || !MeshComp->GetOwner()) return;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MeshComp->GetOwner());
	if (!Boss) return;
	
	UEnemyGolemCombatComponent* GolemCombatComponent = Cast<UEnemyGolemCombatComponent>(Boss->GetCombatComponent());
	if (!GolemCombatComponent) return;
	
	GolemCombatComponent->ShowAttackIndicator();
}

void UANS_AttackIndicator::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
	if (!MeshComp || !MeshComp->GetOwner()) return;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MeshComp->GetOwner());
	if (!Boss) return;
	
	UEnemyGolemCombatComponent* GolemCombatComponent = Cast<UEnemyGolemCombatComponent>(Boss->GetCombatComponent());
	if (!GolemCombatComponent) return;
	
	GolemCombatComponent->UpdateAttackIndicator();
}

void UANS_AttackIndicator::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (!MeshComp || !MeshComp->GetOwner()) return;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MeshComp->GetOwner());
	if (!Boss) return;
	
	UEnemyGolemCombatComponent* GolemCombatComponent = Cast<UEnemyGolemCombatComponent>(Boss->GetCombatComponent());
	if (!GolemCombatComponent) return;
	
	GolemCombatComponent->HideAttackIndicator();
}
