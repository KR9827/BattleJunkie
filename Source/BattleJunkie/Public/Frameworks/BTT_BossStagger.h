// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_BossStagger.generated.h"

class UEnemyGolemCombatComponent;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_BossStagger : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_BossStagger();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	// 非同期タスクを完了させるために保持しておくBTコンポーネント
	TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
	// CombatComponentを保持
	TWeakObjectPtr<UEnemyGolemCombatComponent> GolemCombatComponent;
	
	// よろけ終了通知を受け取る関数
	void OnStaggerFinished(bool bInterrupted);
	
	// デリゲート登録を解除するためのハンドル
	FDelegateHandle StaggerFinishedHandle;
};
