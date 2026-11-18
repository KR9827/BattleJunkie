#include "AnimNotify/AN_StompAttackCollision.h"
#include "Characters/MyCharacter.h"

void UAN_StompAttackCollision::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		// プレイヤーにキャストする
		if (AMyCharacter* Player = Cast<AMyCharacter>(MeshComp->GetOwner()))
		{
			Player->StompAttack(CapsuleRadius, HeightLimit);
		}
	}
}
