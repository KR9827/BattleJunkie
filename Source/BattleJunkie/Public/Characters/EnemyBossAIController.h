// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyBaseAIController.h"
#include "EnemyBossAIController.generated.h"

class AEnemyBossCharacter;
class UEnemyBossCombatComponent;
struct FAIStimulus;
enum class EBossEnemyState : uint8;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UCharacterMovementComponent;

/**
 * 一旦、継承はおいといて、べた書きする
 */
UCLASS()
class BATTLEJUNKIE_API AEnemyBossAIController : public AEnemyBaseAIController
{
	GENERATED_BODY()
	
public:	
	AEnemyBossAIController();
	
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<AEnemyBossCharacter> EnemyBossChar;
	UPROPERTY()
	TObjectPtr<UEnemyBossCombatComponent> BossCombatComponent;
	
	// 状態を変える関数
	UFUNCTION()
	void ChangeBossState(EBossEnemyState NewState);
	
	// 攻撃を決める(BTTにしてBTで呼ぶ)
	UFUNCTION(BlueprintCallable, Category = Attack)
	virtual void DecideAttack();
	
	// プレイヤーの回りを動く計算処理
	virtual void MoveAroundPlayer() override;
	
	// BTSで呼ぶ、距離を計算する関数
	UFUNCTION()
	void UpdateDistance();
	
	// BTTで呼ぶ、次の行動選択の関数
	UFUNCTION()
	virtual void DecideNextAction();
	
	// クールダウンのカウント開始
	UFUNCTION()
    void StartAttackCooldown();
	
	// 死亡した時の処理
	void HandleBossDeath();
	
	// 戦闘開始時にAIをスタートさせる関数
	void StartBattleLogic();
	
	// AIを止める関数
	void StopBattleLogic(FString Reason);
	
	// ===== セッター関数 =====
	FORCEINLINE void SetRecoveryTime(float time) { RecoveryTime = time; }
	FORCEINLINE void SetCooldownTime(float time) { PendingCooldownTime = time; }
	
	// ===== ゲッター関数 =====
	FORCEINLINE float GetRecoveryTime() const { return RecoveryTime; }
	FORCEINLINE float GetCooldownTime() const { return PendingCooldownTime; }

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	
	// プレイヤーを見つけたり見失ったりした時に呼ばれる関数
	virtual void OnTargetDetected(AActor* Actor, FAIStimulus Stimulus) override;
	
	// プレイヤーとの距離で状態を変化する
	virtual void UpdateStateFromDistance(float Distance) override;
	
	// 状態による動きの変化
	virtual void ApplyMovementByState(EBossEnemyState State);
	// プレイヤーを注視しながら動く
	virtual void SetMovementFacingTarget(AEnemyBossCharacter* Boss, UCharacterMovementComponent* MoveComp, float Speed, AActor* TargetActor);
	// 移動方向を見ながら動く
	virtual void SetMovementFacingDirection(AEnemyBossCharacter* Boss, UCharacterMovementComponent* MoveComp, float Speed);
	
	// クールダウンが終わって攻撃可能かどうかのフラグ
	bool CanAttack() const;
	
	// スタンした時に状態を遷移する
	void HandleBossStunned();
	
	// よろけした時に状態を遷移する
	void HandleBossStagger();
	
	// TargetActorをBBから取得する
	AActor* GetTargetActor();
	
	/* 変数 */
	// 攻撃DAから後隙の時間をもらい保持する
	UPROPERTY(BlueprintReadOnly, Category = "Attack")
	float RecoveryTime = 0.0f;
	
	// 攻撃DAからクールダウンの時間をもらい保持する
	UPROPERTY(BlueprintReadOnly, Category = "Attack")
    float PendingCooldownTime = 0.0f;
	
	// クールダウン開始の時間を保持する
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float AttackCooldownEndTime = 0.0f;
	
	UPROPERTY(BlueprintReadOnly, Category ="Distance")
	float DistanceToPlayer = 0.0f;
	
	// スタンを受け取るデリゲート
	FDelegateHandle BossStunnedHandle;
	
	// よろけを受け取るデリゲート
	FDelegateHandle BossStaggerHandle;
};
