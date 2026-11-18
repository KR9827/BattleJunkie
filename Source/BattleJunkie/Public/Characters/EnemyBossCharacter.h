// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyCharacter.h"
#include "Enum/EnemyTypes.h"
#include "EnemyBossCharacter.generated.h"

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
	
protected:
	// 現在の状態
	EBossEnemyState CurrentBossState = EBossEnemyState::Idle;
	
};
