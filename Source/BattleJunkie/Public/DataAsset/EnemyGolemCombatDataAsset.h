#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Enum/AttackTraceTypes.h"
#include "Enum/HitReactionType.h"
#include "EnemyGolemCombatDataAsset.generated.h"

class UAnimMontage;
class UCameraShakeBase;

USTRUCT(BlueprintType)
struct FEnemyGolemAttackInfo
{
	GENERATED_BODY()
	
	// 再生する攻撃のAM
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation|Attack")
	TArray<TObjectPtr<UAnimMontage>> AttackMontages;
	
	// 攻撃力
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float Damage = 10.0f;
	
	// 攻撃判定のトレースの種類
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	FAttackTraceData AttackTrace;
	
	// この攻撃によるリアクションのタイプ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	EHitReactionType HitReaction = EHitReactionType::None;
	
	// 後隙の時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float RecoveryTime = 2.0f;
	
	// 次に攻撃できるまでの時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float CooldownTime = 3.0f;
	
	// カメラシェイク
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	TSubclassOf<UCameraShakeBase> CameraShake;
	
	// ヒットSE
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	TObjectPtr<USoundBase> HitSound = nullptr;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyGolemCombatDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<FEnemyGolemAttackInfo> GolemAttackInfos;
};
