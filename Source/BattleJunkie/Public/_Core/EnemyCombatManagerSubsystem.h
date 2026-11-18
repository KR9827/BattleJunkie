#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EnemyCombatManagerSubsystem.generated.h"

enum class EEnemyAttackType : uint8;		// 前方宣言時の型と、定義時の型が違うから、後ろに`uint8`を付けてそろえる

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyCombatManagerSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	// 攻撃できる枠があるか調べる（空きがあればtrueを返して枠を一つ埋める）
	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool RequestAttackToken(EEnemyAttackType EnemyAttackType, int32 MaxAttackers = 1);
	
	// 攻撃が終わったら枠を空ける
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ReleaseAttackToken(EEnemyAttackType EnemyAttackType);
	
private:
	UPROPERTY()
	TMap<EEnemyAttackType, int32> ActiveAttackersMap;
};
