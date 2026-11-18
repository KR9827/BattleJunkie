#include "AnimNotify/ANS_DodgeCancelWindow.h"
#include "Characters/MyCharacter.h"


void UANS_DodgeCancelWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (AMyCharacter* Player = Cast<AMyCharacter>(MeshComp->GetOwner()))
		{
			Player->SetCanDodgeCancel(true);
		}
	}
}

void UANS_DodgeCancelWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (AMyCharacter* Player = Cast<AMyCharacter>(MeshComp->GetOwner()))
		{
			Player->SetCanDodgeCancel(false);
		}
	}
}
