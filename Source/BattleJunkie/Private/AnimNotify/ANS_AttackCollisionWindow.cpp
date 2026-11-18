#include "AnimNotify/ANS_AttackCollisionWindow.h"
#include "Components/BaseCombatComponent.h"

void UANS_AttackCollisionWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (UBaseCombatComponent * BaseCombatComp = MeshComp->GetOwner()->FindComponentByClass<UBaseCombatComponent>())
		{
			BaseCombatComp->StartAttackTrace();
		}
	}
}

void UANS_AttackCollisionWindow::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (UBaseCombatComponent * BaseCombatComp = MeshComp->GetOwner()->FindComponentByClass<UBaseCombatComponent>())
		{
			BaseCombatComp->TickAttackTrace();
		}
	}
}

void UANS_AttackCollisionWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (UBaseCombatComponent * BaseCombatComp = MeshComp->GetOwner()->FindComponentByClass<UBaseCombatComponent>())
		{
			BaseCombatComp->EndAttackTrace();
		}
	}
}
