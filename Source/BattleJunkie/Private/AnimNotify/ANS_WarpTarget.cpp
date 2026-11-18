// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify/ANS_WarpTarget.h"

#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"

void UANS_WarpTarget::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	UpdateTarget(MeshComp);
}

void UANS_WarpTarget::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
	UpdateTarget(MeshComp);
}

void UANS_WarpTarget::UpdateTarget(USkeletalMeshComponent* MeshComp)
{
	if (!MeshComp || !MeshComp->GetOwner()) return;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MeshComp->GetOwner());
	if (!Boss) return;
	
	UEnemyGolemCombatComponent* GolemCombatComponent = Cast<UEnemyGolemCombatComponent>(Boss->GetCombatComponent());
	if (!GolemCombatComponent) return;
	
	GolemCombatComponent->UpdateWarpTarget();
}
