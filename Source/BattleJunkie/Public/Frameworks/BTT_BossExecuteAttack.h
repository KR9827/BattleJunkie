#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_BossExecuteAttack.generated.h"

class UEnemyGolemCombatComponent;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBTT_BossExecuteAttack : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_BossExecuteAttack();
	
	// タスクが始まった時に呼ばれる関数
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	// タスクが中断した時に呼ばれる関数（保険）
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
protected:	
	// 非同期タスクを完了させるために保持しておくBTコンポーネント
	TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
	
	// CombatComponentを保持
	TWeakObjectPtr<UEnemyGolemCombatComponent> GolemCombatComponent;
	
	// 攻撃終了通知を受け取る関数
	void OnAttackSequenceFinished(bool bInterrupted);
	
	// デリゲート登録を解除するためのハンドル
	FDelegateHandle AttackFinishedHandle;
};
