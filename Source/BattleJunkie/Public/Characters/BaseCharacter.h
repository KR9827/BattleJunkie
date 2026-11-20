// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/DamageableInterface.h"
#include "Enum/HitReactionType.h"
#include "BaseCharacter.generated.h"

// 前方宣言
class UBaseCombatComponent;

// デリゲートの宣言
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangeSignature, float, NewHealth, float, MaxHealth);

UCLASS()
class BATTLEJUNKIE_API ABaseCharacter : public ACharacter, public IDamageableInterface
{
	GENERATED_BODY()

public:
	ABaseCharacter();
	
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	/* イベントディスパッチャ */
	// 死亡イベント
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FOnDeathSignature OnDeath;
	// HP変動イベント
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FOnHealthChangeSignature OnHealthChange;
	
	/* インターフェース */
	virtual void ApplyDamage_Implementation(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType) override;
	
	/* ゲッター関数 */
	FORCEINLINE virtual UBaseCombatComponent* GetCombatComponent() const { return nullptr; }
	FORCEINLINE bool IsDead() const { return bIsDead; }
	FORCEINLINE float GetCurrentHP() const { return CurrentHP; }
	FORCEINLINE float GetMaxHP() const { return MaxHP; }

protected:
	virtual void BeginPlay() override;
	
	// 死亡時の共通処理
	virtual void HandleDeath();
	
	/* ステータス */
	// MaxHP
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	float MaxHP = 100.0f;
   	
	// 今のHP
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	float CurrentHP = 0.0f;
	
	// 死亡判定用内部フラグ
	bool bIsDead = false;
	
};
