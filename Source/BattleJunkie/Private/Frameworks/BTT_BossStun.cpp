// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_BossStun.h"
#include "AIController.h"
#include "Characters/EnemyBossAIController.h"
#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"

UBTT_BossStun::UBTT_BossStun()
{
	NodeName = "Boss Stun";
	
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTT_BossStun::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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
	
	// スタン終了通知を登録
	StunFinishedHandle = GolemCombatComponent->OnStunFinished.AddUObject(
		this,
		&UBTT_BossStun::OnStunFinished
	);
	
	// スタン処理を実行
	if (!GolemCombatComponent->ExecuteStun())
	{
		GolemCombatComponent->OnStunFinished.Remove(StunFinishedHandle);		// 登録を解除
		CachedOwnerComp.Reset();												// nullptrに変える
		GolemCombatComponent.Reset();
		return EBTNodeResult::Failed;
	}
	
	// 進行中にしてBTを止める
	return EBTNodeResult::InProgress;
}

void UBTT_BossStun::OnStunFinished()
{
	UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get();
	if (!OwnerComp) return;
	
	// デリゲート登録を解除
	if (UEnemyGolemCombatComponent* CombatComponent = GolemCombatComponent.Get())
	{
		CombatComponent->OnStunFinished.Remove(StunFinishedHandle);
	}
	
	// 状態を遷移
	AEnemyBossAIController* BossAI = Cast<AEnemyBossAIController>(OwnerComp->GetAIOwner());
	if (BossAI)
	{
		BossAI->ChangeBossState(EBossEnemyState::Recovery);
	}
	
	CachedOwnerComp.Reset();
	GolemCombatComponent.Reset();
	
	
	// BTに終了を伝える
	FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("スタン終了！"));
}

EBTNodeResult::Type UBTT_BossStun::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// デリゲートを解除
	if (UEnemyGolemCombatComponent * CombatComp = GolemCombatComponent.Get())
	{
		CombatComp->OnStunFinished.Remove(StunFinishedHandle);
		CombatComp->CancelStun();
	}
	
	CachedOwnerComp.Reset();
	GolemCombatComponent.Reset();
	
	return Super::AbortTask(OwnerComp, NodeMemory);
}
