// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BTT_RecoveryWait.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/EnemyBossAIController.h"

UBTT_RecoveryWait::UBTT_RecoveryWait()
{
	NodeName = "Recovery Wait";
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTT_RecoveryWait::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	
	AEnemyBossAIController* BossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (!BossAIController) return EBTNodeResult::Failed;
	
	UBlackboardComponent* BBComponent = OwnerComp.GetBlackboardComponent();
	if (!BBComponent) return EBTNodeResult::Failed;
	
	// キャッシュに保持
	CachedOwnerComp = &OwnerComp;
	
	// BBのRecoveryTimeを取得
	RecoveryTime = BossAIController->GetRecoveryTime();
	
	// 後隙が0.0以下なら即終了
	if (RecoveryTime <= 0.0f)
	{
		// クールタイム開始
		BossAIController->StartAttackCooldown();
		
		BossAIController->SetRecoveryTime(0.0f);
		RecoveryTime = 0.0f;
		CachedOwnerComp = nullptr;
		
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("後隙時間が0秒以下でした"));
		return EBTNodeResult::Succeeded;
	}
	
	// タイマーで、時間が終わるまで待つ処理
	BossAIController->GetWorld()->GetTimerManager().SetTimer(
		WaitTimerHandle,
		this,
		&UBTT_RecoveryWait::OnWaitTimeEnded,
		RecoveryTime,
		false
	);
	
	// タイマーが終わるまで待機
	return EBTNodeResult::InProgress;
}

void UBTT_RecoveryWait::OnWaitTimeEnded()
{
	if (!CachedOwnerComp) return;
	
	AEnemyBossAIController* BossAIController = Cast<AEnemyBossAIController>(CachedOwnerComp->GetAIOwner());
	if (!BossAIController) return;
	
	UBlackboardComponent* BBComponent = CachedOwnerComp->GetBlackboardComponent();
	if (!BBComponent) return;
	
	// クールタイム開始
	BossAIController->StartAttackCooldown();
	
	// 変数の値もゼロにする
	BossAIController->SetRecoveryTime(0.0f);
	RecoveryTime = 0.0f;
	
	// BTタスクの完了を通知
	FinishLatentTask(*CachedOwnerComp, EBTNodeResult::Succeeded);
	
	CachedOwnerComp = nullptr;
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 0.2f, FColor::Yellow, TEXT("後隙終了！！"));
}

EBTNodeResult::Type UBTT_RecoveryWait::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::AbortTask(OwnerComp, NodeMemory);
	
	AEnemyBossAIController* BossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (!BossAIController) return EBTNodeResult::Failed;
	
	// タイマーを強制終了
	BossAIController->GetWorld()->GetTimerManager().ClearTimer(WaitTimerHandle);
	
	// 変数をクリアする
	UBlackboardComponent* BBComponent = OwnerComp.GetBlackboardComponent();
	if (!BBComponent) return EBTNodeResult::Failed;
	
	BossAIController->SetRecoveryTime(0.0f);
	RecoveryTime = 0.0f;
	CachedOwnerComp = nullptr;
	
	// デバログ
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Purple, TEXT("後隙が中断されました"));
	
	return EBTNodeResult::Aborted;
}
