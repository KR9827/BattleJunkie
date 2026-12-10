#pragma once

#include "CoreMinimal.h"
#include "Components/EnemyBossCombatComponent.h"
#include "DataAsset/BossEnemyDataAsset.h"
#include "DataAsset/BossEnemyCombatDataAsset.h"
#include "EnemyGolemCombatComponent.generated.h"

class AEnemyBossCharacter;
class AEnemyBossAIController;
class APlayerCharacter;
class AGolemRock;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyGolemCombatComponent : public UEnemyBossCombatComponent
{
	GENERATED_BODY()
	
public:
	UEnemyGolemCombatComponent();
	
	/* キャッシュ用 */	
	TWeakObjectPtr<APlayerCharacter> PlayerChar;
	
	virtual void BeginPlay() override;
	
	//virtual bool ExecuteAttack() override;
	
	// 一瞬の当たり判定用の関数
	void ExecuteImpactTrace();
	
	// MotionWarping用に、追従する座標を計算する関数
	UFUNCTION()
	void UpdateWarpTarget();	
	
	
	/* 攻撃範囲を示す関数 */
	void ShowAttackIndicator();
	void UpdateAttackIndicator();
	void HideAttackIndicator();
	
	// 岩の生成
	void SpawnRock();
	
	
protected:
	
	/* 各攻撃の処理 */
	// 通常攻撃
	virtual void ExecuteNormalAttack() override;
	// スキル攻撃
	virtual void ExecuteSkillAttack() override;
	// スペシャル攻撃
	virtual void ExecuteSpecialAttack() override;
	
	/* スキル攻撃の時に使う */
	// 投げる岩のクラス
	UPROPERTY(EditAnywhere, Category = "Attack|Rock")
	TSubclassOf<AGolemRock> RockClass;
	// 岩の生成位置のソケット名
	UPROPERTY(EditAnywhere, Category = "Attack|Rock")
	FName RockSocketName = TEXT("RockSpawnSocket");
	// 岩の発射速度
	UPROPERTY(EditAnywhere, Category = "Attack|Rock")
	float RockLaunchSpeed = 3000.0f;
	
	/* スペシャル攻撃の時に使う */
	// 両手のソケットの中心の座標を取得する関数
    FVector GetBothHandsCenter() const;
    // 両手の中心の真下にある地面の座標を取得する関数
    FVector GetGroundImpactLocation() const;
	// 溜めアニメーションが終わったら呼ぶ関数
	void OnChargeSpecialAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	// 地面までを探索する距離
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack|Location")
	FVector GroundTraceOffset = FVector(0.0f, 0.0f, 100.0f);
	// 攻撃予測地点（溜め中にプレイヤーの位置を追従する）
	UPROPERTY(BlueprintReadOnly, Category = "Attack|Location")
	FVector PredictedImpactLocation;
	// ワープする距離の調整
	UPROPERTY(EditAnywhere, Category = "Attack|Location", meta = (ClampMin = 0.0f))
	float ImpactReachDistance = 200.0f;
	
	// 追従する位置のオフセット
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack|Location", meta = (ClampMin = 0.0f))
	float OffsetDistance = 0.0f;
	// MotionWarping用の名前
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack|MotionWarping")
	FName WarpTargetName = FName("WarpTarget");
	
	/* 攻撃範囲表示に使う */
	// 範囲表示用のメッシュ
	UPROPERTY(EditAnywhere, Category = "Attack|Indicatior")
	TObjectPtr<UStaticMesh> IndicatorMesh;
	// 範囲表示用のマテリアル
	UPROPERTY(EditAnywhere, Category = "Attack|Indicatior")
	TObjectPtr<UMaterialInterface> IndicatorMaterial;
	// 実際に表示してるコンポーネントを保持
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> IndicatorComponent;
	// 地面から少し浮かせる高さ
	UPROPERTY(EditAnywhere, Category = "Attack|Indicatior")
	float IndicatorHeightOffset = 5.0f;
	
	// 通常攻撃用のDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UBossEnemyCombatDataAsset> GolemNormalAttackDataAsset;
	
	// スキル攻撃用のDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UBossEnemyCombatDataAsset> GolemSkillAttackDataAsset;
	
	// スペシャル攻撃用のDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UBossEnemyCombatDataAsset> GolemSpecialAttackDataAsset;
};
