// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "Enum/EnemyTypes.h"
#include "EnemyCharacter.generated.h"

// 前方宣言
class UEnemyBaseCombatComponent;
class UBehaviorTree;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AEnemyCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	// コンストラクタ
	AEnemyCharacter();
	
	/** 敵の状態に関する変数・関数 */
	// 状態を遷移する関数
	UFUNCTION(BlueprintCallable, Category = "State")
	void SetEnemyState(EEnemyState NewState);
	
	// 現在の状態を取得する関数
	UFUNCTION(BlueprintPure, Category = "State")
	FORCEINLINE EEnemyState GetEnemyState() const {return CurrentState;}
	
	// CombatComponentのゲッターをオーバーライド
	virtual UBaseCombatComponent* GetCombatComponent() const override;
	
	/* ゲッター関数 */
	// キャラのBTを取得
	FORCEINLINE UBehaviorTree* GetBehaviorTreeAsset() const { return BehaviorTreeAsset; }
	// キャラの攻撃タイプを取得
	FORCEINLINE EEnemyAttackType GetEnemyAttackType() const {return EnemyAttackType;}
	
protected:
	virtual void BeginPlay() override;
	
	// 敵専用の戦闘コンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UEnemyBaseCombatComponent> EnemyCombatComponent;
	
	// 現在の状態
	EEnemyState CurrentState = EEnemyState::Idle;
	
	// エディタ側でどのBehaviorTreeを使うか選べるようにする
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;
	
	// キャラの攻撃タイプを選択
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	EEnemyAttackType EnemyAttackType = EEnemyAttackType::None;
};
