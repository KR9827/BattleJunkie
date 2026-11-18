#include "AnimNotify/AN_DodgeEnd.h"
#include "Characters/PlayerCharacter.h"
#include "Components/PlayerCombatComponent.h"

void UAN_DodgeEnd::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			if (UPlayerCombatComponent* CombatComp = Cast<UPlayerCombatComponent>(Player->GetCombatComponent()))
			{
				CombatComp->OnDodgeEnd();
			}
		}
	}
}
