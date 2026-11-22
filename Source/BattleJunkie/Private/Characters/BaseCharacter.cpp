#include "Characters/BaseCharacter.h"

#include "Components/BaseCombatComponent.h"
#include "Engine/DamageEvents.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentHP = MaxHP;
}

void ABaseCharacter::ApplyDamage_Implementation(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType)
{
	// すでに死んでるなら処理しない
	if (bIsDead) return;
	
	// TakeDamageを読んでHP計算
	FDamageEvent DamageEvent;
	AController* EventInstigator = DamageCauser ? DamageCauser->GetInstigatorController() : nullptr;
	TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	
	// 被弾時のアニメーション等の戦闘処理
	if (UBaseCombatComponent* CombatComponent = GetCombatComponent())
	{
		CombatComponent->HandleTakeDamage(Damage, StunValue, DamageCauser, HitReactionType);
	}
}

float ABaseCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	if (bIsDead) return 0.0f;
	
	CurrentHP = FMath::Clamp(CurrentHP - ActualDamage, 0.0f, MaxHP);
	
	// HPが変動したことを通知する
	OnHealthChange.Broadcast(CurrentHP, MaxHP);
	
	// デバ表示
	const FString HitActorName = GetNameSafe(this);
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("被弾したキャラ：%s, Damage：%.1f"), *HitActorName, ActualDamage));
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("被弾したキャラ：%s, 現在のHP：%.1f / %.1f"), *HitActorName, CurrentHP, MaxHP));
	
	if (CurrentHP <= 0.0f)
	{
		HandleDeath();
	}
	
	return ActualDamage;
}

void ABaseCharacter::HandleDeath()
{
	if (bIsDead) return;
	
	bIsDead = true;
	
	// 死亡したことを通知
	OnDeath.Broadcast();
	
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("死亡した！！！"));
}
