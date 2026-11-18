#include "Frameworks/BTT_DecideAttack.h"
#include "AIController.h"
#include "Characters/EnemyBossAIController.h"
#include "Math/UnitConversion.h"

UBTT_DecideAttack::UBTT_DecideAttack()
{
	NodeName = "Decide Attack";
}

EBTNodeResult::Type UBTT_DecideAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{	
	AEnemyBossAIController * BossAIController = Cast<AEnemyBossAIController>(OwnerComp.GetAIOwner());
	if (BossAIController)
	{
		BossAIController->DecideAttack();
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("攻撃を選択！"));
		
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
