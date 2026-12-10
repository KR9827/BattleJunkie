// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_BossStagger.h"
#include "AIController.h"
#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyBossCombatComponent.h"
#include "Characters/EnemyBossAIController.h"

UBTT_BossStagger::UBTT_BossStagger()
{
	NodeName = "Boss Stagger";
	
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTT_BossStagger::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("BossStaggerのExecuteTaskの最初は読まれてる"));
	
	AAIController* MyController = OwnerComp.GetAIOwner();
	if (!MyController) return EBTNodeResult::Failed;
	
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(MyController->GetPawn());
	if (!Boss) return EBTNodeResult::Failed;
	
	UEnemyBossCombatComponent* CombatComponent = Cast<UEnemyBossCombatComponent>(Boss->GetCombatComponent());
	if (!CombatComponent) return EBTNodeResult::Failed;
	
	// キャッシュに保持（終了時にタスクを完了させるため）
	CachedOwnerComp = &OwnerComp;
	BossCombatComponent = CombatComponent;
	
	// よろけ終了通知を登録
	StaggerFinishedHandle = BossCombatComponent->OnStaggerFinished.AddUObject(this, &UBTT_BossStagger::OnStaggerFinished);
	
	// よろけ処理を実行
	if (!BossCombatComponent->ExecuteStagger())
	{
		BossCombatComponent->OnStaggerFinished.Remove(StaggerFinishedHandle);
		CachedOwnerComp.Reset();
		BossCombatComponent.Reset();
		
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("ExecuteStaggerがfalseになってる"));
		
		return EBTNodeResult::Failed;
	}
	
	// 進行中にしてBTを止める
	return EBTNodeResult::InProgress;
}

void UBTT_BossStagger::OnStaggerFinished(bool bInterrupted)
{
	UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get();
	if (!OwnerComp) return;
	
	// デリゲート登録を解除
	if (UEnemyBossCombatComponent* CombatComponent = BossCombatComponent.Get())
	{
		CombatComponent->OnStaggerFinished.Remove(StaggerFinishedHandle);
	}
	
	// 状態を遷移
	AEnemyBossAIController* BossAI = Cast<AEnemyBossAIController>(OwnerComp->GetAIOwner());
	if (BossAI)
	{
		BossAI->ChangeBossState(EBossEnemyState::Recovery);
	}
	
	CachedOwnerComp.Reset();
	BossCombatComponent.Reset();
	
	// BTに終了を伝える
	FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("よろけ終了！"));
}

EBTNodeResult::Type UBTT_BossStagger::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// デリゲート登録を解除
	if (UEnemyBossCombatComponent* CombatComponent = BossCombatComponent.Get())
	{
		CombatComponent->OnStaggerFinished.Remove(StaggerFinishedHandle);
	}
	
	CachedOwnerComp.Reset();
	BossCombatComponent.Reset();
	
	return Super::AbortTask(OwnerComp, NodeMemory);
}