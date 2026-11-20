#pragma once

#include "CoreMinimal.h"
#include "Components/EnemyBaseCombatComponent.h"
#include "DataAsset/BossEnemyDataAsset.h"
#include "DataAsset/EnemyGolemCombatDataAsset.h"
#include "EnemyGolemCombatComponent.generated.h"

class AEnemyBossCharacter;
class AEnemyBossAIController;
class APlayerCharacter;
class AGolemRock;

// 攻撃全体の終了を通知するデリゲートの宣言
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAttackSequenceFinished, bool);		// デリゲートの型を定義、OneParam：通知するときの引数が1つ
// スタン終了を通知するデリゲートの宣言
DECLARE_MULTICAST_DELEGATE(FOnStunFinished);

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UEnemyGolemCombatComponent : public UEnemyBaseCombatComponent
{
	GENERATED_BODY()
	
public:
	UEnemyGolemCombatComponent();
	
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<AEnemyBossCharacter> EnemyBossChar;
	
	UPROPERTY()
	TObjectPtr<AEnemyBossAIController> BossAIController;
	
	TWeakObjectPtr<APlayerCharacter> PlayerChar;
	
	virtual void BeginPlay() override;
	
	virtual bool ExecuteAttack() override;
	
	// 一瞬の当たり判定用の関数
	void ExecuteImpactTrace();
	
	// MotionWarping用に、追従する座標を計算する関数
	UFUNCTION()
	void UpdateWarpTarget();	
	
	// 攻撃終了通知
    FOnAttackSequenceFinished OnAttackSequenceFinished;
	
	/* 攻撃範囲を示す関数 */
	void ShowAttackIndicator();
	void UpdateAttackIndicator();
	void HideAttackIndicator();
	
	// 岩の生成
	void SpawnRock();
	
	// スタン時の処理
	bool ExecuteStun();	
	// スタン終了を通知
	FOnStunFinished OnStunFinished;
	// タイマーをクリアする関数
	void CancelStun();
	
protected:
	virtual void HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType) override;
	
	/* 当たり判定のオーバーライド */
	virtual void StartAttackTrace() override;
	virtual void TickAttackTrace() override;
	virtual void EndAttackTrace() override;
	
	/* 各攻撃の処理 */
	// 通常攻撃
	void ExecuteNormalAttack();
	// スキル攻撃
	void ExecuteSkillAttack();
	// スペシャル攻撃
	void ExecuteSpecialAttack();
	
	// 攻撃が終わったら呼ぶ関数
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	
	/* スタン処理 */
	// スタンが終わったら呼ぶ関数
	void OnStunEnd();
	FTimerHandle StunTimerHandle;
	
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
	UPROPERTY(EditAnywhere, Category = "Attack|Indicator")
	TObjectPtr<UMaterialInterface> IndicatorMaterial;
	// 実際に表示してるコンポーネントを保持
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> IndicatorComponent;
	// 地面から少し浮かせる鷹さ
	UPROPERTY(EditAnywhere, Category = "Attack|Indicator")
	float IndicatorHeightOffset = 5.0f;
	
	// エディタからDAをセットする変数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UBossEnemyDataAsset> GolemDataAsset;
	
	// 通常攻撃用のDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UEnemyGolemCombatDataAsset> GolemNormalAttackDataAsset;
	
	// スキル攻撃用のDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UEnemyGolemCombatDataAsset> GolemSkillAttackDataAsset;
	
	// スペシャル攻撃用のDA
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DataAsset")
	TObjectPtr<UEnemyGolemCombatDataAsset> GolemSpecialAttackDataAsset;
	
	// 現在の攻撃を保持する変数
	UPROPERTY(BlueprintReadOnly, Category = "Attack")
	FEnemyGolemAttackInfo CurrentAttackInfo;
};
