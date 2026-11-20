#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Enum/HitReactionType.h"
#include "Enum/AttackTraceTypes.h"
#include "Enum/PlayerTypes.h"
#include "PlayerComboDataAsset.generated.h"

class UPlayerComboDataAsset;
class UAnimMontage;
class UCameraShakeBase;

USTRUCT(BlueprintType)
struct FComboAttackInfo
{
	GENERATED_BODY()
	
	// 再生するアニメーション
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	UAnimMontage* AttackMontage = nullptr;
	
	// 攻撃力
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	float Damage = 10.0f;
	
	// 敵に与えるスタン値
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	float StunDamage = 10.0f;
	
	// 攻撃判定のトレースの種類
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	FAttackTraceData AttackTrace;
	
	// この攻撃によるリアクションのタイプ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	EHitReactionType HitReaction = EHitReactionType::None;
	
	// この攻撃はどちらの手で攻撃するか
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	EAttackHand AttackHand = EAttackHand::Right;
	
	// カメラシェイク
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	TSubclassOf<UCameraShakeBase> CameraShake;
	
	// ヒットストップの時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	float HitStopTime = 0.05f;
	
	// 硬直時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	float PostAttackDelay =  0.1f;
	
	// ヒットSE
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	TObjectPtr<USoundBase> HitSound = nullptr;
	
	// ヒットエフェクト
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	//TObjectPtr<UNiagaraSystem> HitEffect = nullptr;
	
	// ドッジによるキャンセルを許可する
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	bool bAllowDodgeCancel = false;
	
	// 攻撃の後に弱攻撃が入力されたら次に流すアセット（無ければ空欄）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	UPlayerComboDataAsset* NextLightAttack = nullptr;
		
	// 攻撃の後に強攻撃が入力されたら次に流すアセット（無ければ空欄）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	UPlayerComboDataAsset* NextHeavyAttack = nullptr;
};

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UPlayerComboDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	FComboAttackInfo AttackInfo;
};
