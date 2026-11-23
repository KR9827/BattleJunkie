// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyCharacter.h"
#include "Enum/EnemyTypes.h"
#include "EnemyBossCharacter.generated.h"

// デリゲートの宣言
DECLARE_MULTICAST_DELEGATE(FOnBossStunned);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStunValueChangeSignature, float, NewStunValue, float, MaxStunValue);
// ひるみ開始のデリゲート
DECLARE_MULTICAST_DELEGATE(FOnBossStagger);
// ボスを消す時のデリゲート
DECLARE_MULTICAST_DELEGATE(FOnBossRemoved);

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AEnemyBossCharacter : public AEnemyCharacter
{
	GENERATED_BODY()
	
public:
	// 状態を遷移する関数
	UFUNCTION(BlueprintCallable, Category = "State")
	void SetBossState(EBossEnemyState NewState);
	
	// 現在の状態を取得
	UFUNCTION(BlueprintCallable, Category = "State")
	FORCEINLINE EBossEnemyState GetBossState() const { return CurrentBossState; }
	
	// 攻撃を受けてスタン値を増やす
	void AddStunValue(float StunAmount);
	
	// スタン値をリセットする
	void ResetStunValue();
	
	/* デリゲート */
	// スタンしたことを通知
	FOnBossStunned OnBossStunned;
	// スタン値が変動したことを通知
	FOnStunValueChangeSignature OnStunValueChange;
	// ひるんだ事を通知
	FOnBossStagger OnBossStagger;
	// 敵が消される時に通知
	FOnBossRemoved OnBossRemoved;
	
	// ゲッター関数
	FORCEINLINE float GetCurrentStunValue() const { return CurrentStunValue; }
	FORCEINLINE float GetMaxStunValue() const { return MaxStunValue; }
	
protected:
	virtual void BeginPlay();
	
	// 現在の状態
	EBossEnemyState CurrentBossState = EBossEnemyState::Idle;
	
	// スタンになる上限値
	UPROPERTY(EditAnywhere, Category = "Status")
	float MaxStunValue = 100.0f;
	
	// 現在溜まってるスタン値
	UPROPERTY(EditAnywhere, Category = "Status")
	float CurrentStunValue = 0.0f;
	
	// スタン最大値の時の処理
	void HandleStun();
	
	// ひるんだ事を通知する処理
	void HandleStagger();
	
	// 死亡時の処理
	UFUNCTION()
	void OnBossDeath();
	// 死亡AM終了を受け取った時の処理
	void OnDeathMontageFinished();
	
private:
	// ひるんだ回数を保持
	int32 StaggerCount = 0;
};
