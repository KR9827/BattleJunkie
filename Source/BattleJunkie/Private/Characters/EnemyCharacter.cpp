#include "Characters/EnemyCharacter.h"
#include "Components/EnemyBaseCombatComponent.h"

AEnemyCharacter::AEnemyCharacter()
{
	// tickをoff
	PrimaryActorTick.bCanEverTick = false;
	
	// Componentの生成
	EnemyCombatComponent = CreateDefaultSubobject<UEnemyBaseCombatComponent>(TEXT("EnemyBaseCombatComponent"));
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	
}

UBaseCombatComponent* AEnemyCharacter::GetCombatComponent() const
{
	return EnemyCombatComponent;
}

void AEnemyCharacter::SetEnemyState(EEnemyState NewState)
{
	if (CurrentState == NewState) return;
	// 状態を変更する
	CurrentState = NewState;
}
