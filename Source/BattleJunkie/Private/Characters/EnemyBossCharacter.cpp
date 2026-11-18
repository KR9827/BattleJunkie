// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyBossCharacter.h"


void AEnemyBossCharacter::SetBossState(EBossEnemyState NewState)
{
	if (CurrentBossState == NewState) return;
	
	CurrentBossState = NewState;
}
