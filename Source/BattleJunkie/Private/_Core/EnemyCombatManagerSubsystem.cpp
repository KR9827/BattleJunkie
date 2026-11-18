#include "_Core/EnemyCombatManagerSubsystem.h"
#include "Enum/EnemyTypes.h"

bool UEnemyCombatManagerSubsystem::RequestAttackToken(EEnemyAttackType EnemyAttackType, int32 MaxAttackers)
{
	int32& CurrentCount = ActiveAttackersMap.FindOrAdd(EnemyAttackType, 0);
	if (CurrentCount < MaxAttackers)
	{
		CurrentCount++;
		return true;
	}
	
	return false;
}

void UEnemyCombatManagerSubsystem::ReleaseAttackToken(EEnemyAttackType EnemyAttackType)
{
	if (int32* CurrentCount = ActiveAttackersMap.Find(EnemyAttackType))			// Findの戻り値がポインタ
	{
		*CurrentCount = FMath::Max(0, *CurrentCount - 1);
	}
}
