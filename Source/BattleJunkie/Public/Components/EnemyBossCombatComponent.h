// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/EnemyBaseCombatComponent.h"
#include "DataAsset/BossEnemyDataAsset.h"
#include "DataAsset/BossEnemyCombatDataAsset.h"
#include "EnemyBossCombatComponent.generated.h"

class AEnemyBossCharacter;
class AEnemyBossAIController;
class UBossEnemyDataAsset;

// 攻撃全体の終了を通知するデリゲートの宣言
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAttackSequenceFinished, bool);			// デリゲートの型を定義、OneParam：通知するときの引数が1つ
// よろけ終了を通知するデリゲートの宣言
DECLARE_MULTICAST_DELEGATE_OneParam(FOnStaggerFinished, bool);
// スタン終了を通知するデリゲートの宣言
DECLARE_MULTICAST_DELEGATE(FOnStunFinished);
// 死亡AM終了を通知するデリゲート
DECLARE_MULTICAST_DELEGATE(FOnDeathSequenceFinished);

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyBossCombatComponent : public UEnemyBaseCombatComponent
{
	GENERATED_BODY()
	
public:
	UEnemyBossCombatComponent();
	
	virtual bool ExecuteAttack() override;
	
	// 攻撃終了通知
	FOnAttackSequenceFinished OnAttackSequenceFinished;
	
	// よろけ時の処理
	bool ExecuteStagger();
	// よろけ終了を通知
	FOnStaggerFinished OnStaggerFinished;
	
	// スタン時の処理
	bool ExecuteStun();	
	// スタン終了を通知
	FOnStunFinished OnStunFinished;
	// タイマーをクリアする関数
	void CancelStun();
	
	// 死亡した時の処理
	bool PlayDeathMontage();
	// 死亡AM終了を通知
	FOnDeathSequenceFinished OnDeathSequenceFinished;
	
protected:
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<AEnemyBossCharacter> EnemyBossChar;
	UPROPERTY()
	TObjectPtr<AEnemyBossAIController> BossAIController;
	
	virtual void BeginPlay() override;
	virtual void HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType) override;
	
	/* 当たり判定のオーバーライド */
	virtual void StartAttackTrace() override;
	virtual void TickAttackTrace() override;
	virtual void EndAttackTrace() override;
	
	/* 各攻撃の処理 */
	// 通常攻撃
	virtual void ExecuteNormalAttack();
	// スキル攻撃
	virtual void ExecuteSkillAttack();
	// スペシャル攻撃
	virtual void ExecuteSpecialAttack();
	
	// 攻撃が終わったら呼ぶ関数
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	
	/* よろけ処理 */
	// よろけが終わったら呼ぶ関数
	void OnStaggerEnd(UAnimMontage* Montage, bool bInterrupted);
	
	/* スタン処理 */
	// スタンが終わったら呼ぶ関数
	void OnStunEnd();
	// スタン時のタイマーハンドル
	FTimerHandle StunTimerHandle;
	
	/* 死亡処理 */
	// 死亡AMが終わったら呼ぶ関数
	void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	// 時間が経過したら呼ぶ関数
	void OnRagdollTimeFinished();
	// タイマーハンドル
	FTimerHandle RagdollTimerHandle;
	// 倒れて消えるまでの時間
	UPROPERTY(EditAnywhere, Category = "Death|Time")
	float RagdollDuration = 5.0f;
	
	// よろけやスタン、死亡AMなどのDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UBossEnemyDataAsset> HitReactionDataAsset;
	
	// 現在の攻撃を保持する変数
	UPROPERTY(BlueprintReadOnly, Category = "Attack")
	FBossEnemyAttackInfo CurrentAttackInfo;
};
