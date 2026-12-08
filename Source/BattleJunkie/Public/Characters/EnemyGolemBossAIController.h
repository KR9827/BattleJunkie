// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyBossAIController.h"
#include "EnemyGolemBossAIController.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AEnemyGolemBossAIController : public AEnemyBossAIController
{
	GENERATED_BODY()
	
public:
	AEnemyGolemBossAIController();
	
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	
	// 攻撃を決める
	virtual void DecideAttack() override;
	// 次の行動選択
	virtual void DecideNextAction() override;
	
	// 状態による動きの変化
	virtual void ApplyMovementByState(EBossEnemyState State) override;
	
	// スペシャル攻撃も出すようになるフラグ
	bool bTriggerHalfHP = false;
};
