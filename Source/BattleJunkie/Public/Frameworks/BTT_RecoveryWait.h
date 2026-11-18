// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_RecoveryWait.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_RecoveryWait : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_RecoveryWait();
	
protected:
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	// タイマーが終わった時に呼ばれる関数
	UFUNCTION()
	void OnWaitTimeEnded();
	
	// 非同期タスクを完了させるために保持しておくBTコンポーネント
	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
	
	// タイマー用ハンドル
	FTimerHandle WaitTimerHandle;
	
	// 後隙の時間を受け取る変数
	float RecoveryTime = 0.0f;
};
