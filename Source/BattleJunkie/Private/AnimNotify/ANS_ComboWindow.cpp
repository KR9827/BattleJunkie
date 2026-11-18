#include "AnimNotify/ANS_ComboWindow.h"
#include "Characters/PlayerCharacter.h"
#include "Components/PlayerCombatComponent.h"

void UANS_ComboWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			if (UPlayerCombatComponent* CombatComp = Cast<UPlayerCombatComponent>(Player->GetCombatComponent()))
			{
				// 通知の範囲に入ったら次のコンボ入力を受け付ける状態にする
				CombatComp->SetCanComboNext(true);
			}
		}
	}
}

void UANS_ComboWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	if (MeshComp && MeshComp->GetOwner())
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner()))
		{
			if (UPlayerCombatComponent* CombatComp = Cast<UPlayerCombatComponent>(Player->GetCombatComponent()))
			{
				// 通知の範囲に入ったら次のコンボ入力を受け付ける状態にする
				CombatComp->SetCanComboNext(false);
			}
		}
	}
}
