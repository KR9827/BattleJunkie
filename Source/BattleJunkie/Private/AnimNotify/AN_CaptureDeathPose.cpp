// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify/AN_CaptureDeathPose.h"

#include "Characters/PlayerCharacter.h"
#include "Components/PlayerCombatComponent.h"

void UAN_CaptureDeathPose::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			Player->DeathPoseCaptured();
		}
	}
}
