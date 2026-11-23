// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyBossCharacter.h"

#include "Characters/EnemyBossAIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/EnemyGolemCombatComponent.h"

void AEnemyBossCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	OnDeath.AddDynamic(this, &AEnemyBossCharacter::OnBossDeath);
}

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
	
	// スタン値が1/3と2/3の時、ひるませる
	const float StaggerThreshold = MaxStunValue * (StaggerCount + 1) / 3.0f;
	if (StaggerCount < 2 && CurrentStunValue >= StaggerThreshold)
	{
		StaggerCount++;
		HandleStagger();
	}
	
	if (CurrentStunValue >= MaxStunValue)
	{
		HandleStun();
	}
}

void AEnemyBossCharacter::ResetStunValue()
{
	CurrentStunValue = 0.0f;
	StaggerCount = 0;
	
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

void AEnemyBossCharacter::HandleStagger()
{
	// ひるんだ事を通知
	OnBossStagger.Broadcast();
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, TEXT("ボスがひるんだ！！！"));
}

void AEnemyBossCharacter::OnBossDeath()
{
	// AIを止める
	if (AEnemyBossAIController* BossAI = Cast<AEnemyBossAIController>(GetController()))
	{
		BossAI->HandleBossDeath();
	}
	
	// 当たり判定を消す
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	// 死亡演出
	UEnemyGolemCombatComponent* CombatComp = Cast<UEnemyGolemCombatComponent>(GetCombatComponent());
	if (CombatComp && CombatComp->PlayDeathMontage())
	{
		CombatComp->OnDeathSequenceFinished.AddUObject(this, &AEnemyBossCharacter::OnDeathMontageFinished);
	}
	else
	{
		OnBossRemoved.Broadcast();
		Destroy();
	}
}

void AEnemyBossCharacter::OnDeathMontageFinished()
{
	OnBossRemoved.Broadcast();
	Destroy();
}
