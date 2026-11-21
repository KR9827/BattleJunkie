// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyBossCharacter.h"


void AEnemyBossCharacter::SetBossState(EBossEnemyState NewState)
{
	if (CurrentBossState == NewState) return;
	
	CurrentBossState = NewState;
}

void AEnemyBossCharacter::AddStunValue(float StunAmount)
{
	if (bIsDead || StunAmount <= 0.0f || CurrentBossState == EBossEnemyState::Stun) return;
	
	// スタン値に加算する
	CurrentStunValue = FMath::Clamp(CurrentStunValue + StunAmount, 0.0f, MaxStunValue);
	
	// スタン値が変動したことを通知する
	OnStunValueChange.Broadcast(CurrentStunValue, MaxStunValue);
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, FString::Printf(TEXT("スタン値：%.1f / %.1f"), CurrentStunValue, MaxStunValue));
	
	if (CurrentStunValue >= MaxStunValue)
	{
		HandleStun();
	}
}

void AEnemyBossCharacter::ResetStunValue()
{
	CurrentStunValue = 0.0f;
	
	// スタン値が変動したことを通知する
	OnStunValueChange.Broadcast(CurrentStunValue, MaxStunValue);
}

void AEnemyBossCharacter::HandleStun()
{
	// スタン値をリセットする
	ResetStunValue();
	
	// スタンした事を通知
	OnBossStunned.Broadcast();
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, TEXT("ボスがスタン中！！！"));
}
