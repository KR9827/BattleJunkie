#include "AnimNotify/ANS_AttackFlyingWindow.h"
#include "Characters/MyCharacter.h"

void UANS_AttackFlyingWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (AMyCharacter* Player = Cast<AMyCharacter>(MeshComp->GetOwner()))
		{
			// 飛んでる状態にする
			Player->SetAttackFlyingMode(true);
		}
	}
}

void UANS_AttackFlyingWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (AMyCharacter* Player = Cast<AMyCharacter>(MeshComp->GetOwner()))
		{
			// 歩いている（地面についてる）状態にする
			Player->SetAttackFlyingMode(false);
		}
	}
}
