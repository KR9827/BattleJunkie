// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BaseCombatComponent.h"
#include "Enum/EnemyTypes.h"
#include "EnemyBaseCombatComponent.generated.h"

class AEnemyCharacter;
class AEnemyBaseAIController;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyBaseCombatComponent : public UBaseCombatComponent
{
	GENERATED_BODY()
	
public:
	UEnemyBaseCombatComponent();
	
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<AEnemyCharacter> EnemyChar;
	
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> SkeletalMesh;
	
	UPROPERTY()
	AEnemyBaseAIController* EAIC;
	
	virtual void BeginPlay() override;
	
	// 攻撃アニメーションを再生する
	virtual bool ExecuteAttack();
	
	/* ゲッター関数 */
	FORCEINLINE float GetCombatRangeMin() const { return CombatRangeMin;}
    FORCEINLINE float GetCombatRangeMax() const { return CombatRangeMax;}
	
	FORCEINLINE int32 GetMaxAttackers() const { return MaxAttackers; }
	
	
protected:
	virtual void HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType) override;
	
	/* 当たり判定のオーバーライド */
	virtual void StartAttackTrace() override;
	virtual void TickAttackTrace() override;
	virtual void EndAttackTrace() override;
	
	// 戦闘態勢を取る距離の最小値
	UPROPERTY(EditAnywhere, Category = "AI|Distance")
	float CombatRangeMin = 300.0f;
	
	// 戦闘態勢を取る距離の最大値
	UPROPERTY(EditAnywhere, Category = "AI|Distance")
	float CombatRangeMax = 600.0f;	
	
	// キャラの攻撃権取得できる人数
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	int32 MaxAttackers = 1;
	
	// エディタからDAをセットする変数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	class UEnemyDataAsset* EnemyDataAsset;

private:
	// 攻撃がプレイヤーに当たったかのフラグ
	UPROPERTY()
	TArray<AActor*> HitActorsList;
	
};
