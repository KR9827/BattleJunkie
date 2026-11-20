// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/EnemyBaseCombatComponent.h"
#include "Characters/EnemyCharacter.h"
#include "DataAsset/EnemyDataAsset.h"
#include "Characters/EnemyBaseAIController.h"

UEnemyBaseCombatComponent::UEnemyBaseCombatComponent()
{
	
}

void UEnemyBaseCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (!OwnerChar) return;
	
	EnemyChar = Cast<AEnemyCharacter>(OwnerChar);
	if (!EnemyChar) return;
	
	SkeletalMesh = OwnerChar->GetMesh();
	if (!SkeletalMesh) return;
	
	EAIC = Cast<AEnemyBaseAIController>(OwnerChar->GetController());
	if (!EAIC) return;
	
	FString MeshStatus = SkeletalMesh ? SkeletalMesh->GetName() : TEXT("nullptr(Baseの方！！メッシュが取れてない！)");
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("SkeletalMesh : %s"), *MeshStatus));
}

bool UEnemyBaseCombatComponent::ExecuteAttack()
{
	UAnimMontage* SelectMontage = nullptr;
	
	if (EnemyDataAsset && EnemyDataAsset->AnimData.AttackMontages.Num() > 0)
	{
		// ランダムに選ぶ
		int32 RandomIndex = FMath::RandRange(0, EnemyDataAsset->AnimData.AttackMontages.Num() - 1);
		
		SelectMontage = EnemyDataAsset->AnimData.AttackMontages[RandomIndex];
	}
	
	if (SelectMontage)
	{
		EnemyChar->PlayAnimMontage(SelectMontage);
	}
	
	return true;
}

/* 当たり判定 */
void UEnemyBaseCombatComponent::StartAttackTrace()
{
	
}

void UEnemyBaseCombatComponent::TickAttackTrace()
{
	
}

void UEnemyBaseCombatComponent::EndAttackTrace()
{
	
}

void UEnemyBaseCombatComponent::HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType)
{
	
}
