#include "AnimNotify/ANS_DodgeInvincibleWindow.h"
#include "Characters/PlayerCharacter.h"
#include "Components/PlayerCombatComponent.h"

void UANS_DodgeInvincibleWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			if (UPlayerCombatComponent* CombatComp = Cast<UPlayerCombatComponent>(Player->GetCombatComponent()))
			{
				CombatComp->SetDodgeInvincible(true);
			}
		}
	}
}

void UANS_DodgeInvincibleWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			if (UPlayerCombatComponent* CombatComp = Cast<UPlayerCombatComponent>(Player->GetCombatComponent()))
			{
				CombatComp->SetDodgeInvincible(false);
			}
		}
	}
}
