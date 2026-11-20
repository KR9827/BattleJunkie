#include "Frameworks/BTT_BossExecuteAttack.h"
#include "AIController.h"
#include "Characters/EnemyBossAIController.h"
#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"

UBTT_BossExecuteAttack::UBTT_BossExecuteAttack()
{
	NodeName = "Boss Execute Attack";
	
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTT_BossExecuteAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* MyController = OwnerComp.GetAIOwner();
	if (!MyController) return EBTNodeResult::Failed;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MyController->GetPawn());
	if (!Boss) return EBTNodeResult::Failed;
	
	UEnemyGolemCombatComponent* CombatComponent = Cast<UEnemyGolemCombatComponent>(Boss->GetCombatComponent());
	if (!CombatComponent) return EBTNodeResult::Failed;
	
	// キャッシュに保持（終了時にタスクを完了させるため）
	CachedOwnerComp = &OwnerComp;
	GolemCombatComponent = CombatComponent;
	
	// 攻撃終了通知を登録
	AttackFinishedHandle = GolemCombatComponent->OnAttackSequenceFinished.AddUObject(
		this,
		&UBTT_BossExecuteAttack::OnAttackSequenceFinished
	);	
	
	// 攻撃を実行
	if (!CombatComponent->ExecuteAttack())
	{
		GolemCombatComponent->OnAttackSequenceFinished.Remove(AttackFinishedHandle);		// 登録を解除
		CachedOwnerComp.Reset();															// nullptrに変える
		GolemCombatComponent.Reset();
		return EBTNodeResult::Failed;
	}
	
	// デバログ
    EBossEnemyState CurrentState = Boss->GetBossState();
    FString DebugMessage = (CurrentState == EBossEnemyState::Attack ? TEXT("通常攻撃！") : CurrentState == EBossEnemyState::SkillAttack ? TEXT("スキル攻撃！") : TEXT("スペシャル攻撃！"));
    GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, DebugMessage);
	
	// 進行中にしてBTを止める
	return EBTNodeResult::InProgress;
}

void UBTT_BossExecuteAttack::OnAttackSequenceFinished(bool bInterrupted)
{
	UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get();		// 弱参照から生ポインタを取得
	if (!OwnerComp) return;
	
	// デリゲート登録を解除
	if (UEnemyGolemCombatComponent * CombatComp = GolemCombatComponent.Get())
	{
		CombatComp->OnAttackSequenceFinished.Remove(AttackFinishedHandle);
	}
	
	if (!bInterrupted)
	{
		AEnemyBossAIController* BossAI = Cast<AEnemyBossAIController>(OwnerComp->GetAIOwner());
		if (BossAI)
		{
			BossAI->ChangeBossState(EBossEnemyState::Recovery);
		}
	}
	
	CachedOwnerComp.Reset();
	GolemCombatComponent.Reset();

	// BTに終了を伝える
	FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, bInterrupted ? TEXT("攻撃中断！") : TEXT("攻撃終了！"));
}

EBTNodeResult::Type UBTT_BossExecuteAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// デリゲート登録を解除
	if (UEnemyGolemCombatComponent* CombatComp = GolemCombatComponent.Get())
	{
		CombatComp->OnAttackSequenceFinished.Remove(AttackFinishedHandle);
	}
	
	// 強制的にタスクが中断された場合の予防
	CachedOwnerComp.Reset();
	GolemCombatComponent.Reset();
	
	return Super::AbortTask(OwnerComp, NodeMemory);
}
