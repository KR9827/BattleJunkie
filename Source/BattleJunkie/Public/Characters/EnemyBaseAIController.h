#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyBaseAIController.generated.h"

struct FAIStimulus;
enum class EEnemyState : uint8;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class AEnemyCharacter;
class UEnemyBaseCombatComponent;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AEnemyBaseAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	// コンストラクタ
	AEnemyBaseAIController();
	
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<AEnemyCharacter> EnemyChar;
	
	// ===== ※CombatComponentから情報を取得する形でいいのか迷い中 ======
	UPROPERTY()
	TObjectPtr<UEnemyBaseCombatComponent> EnemyBaseCombatComponent;
	
	// 状態を変える関数
	UFUNCTION()
	void ChangeEnemyState(EEnemyState NewState);
	
	// BTSで呼ぶ関数
	UFUNCTION()
	void UpdateCombatDistance();

protected:
	virtual void BeginPlay() override;
	
	// AIControllerがポーンのコントローラーを解除した時に呼ばれる関数
	virtual void OnUnPossess() override;
	
	virtual void OnPossess(APawn* InPawn) override;
	
	// プレイヤーを見つけたり見失ったりした時に呼ばれる通知用の関数
	UFUNCTION()
	virtual void OnTargetDetected(AActor* Actor, FAIStimulus Stimulus);	

	// ターゲットの周りの移動目標地点を計算
	UFUNCTION(BlueprintCallable, Category = "AI|Movement")
	virtual void MoveAroundPlayer();
	
	// プレイヤーとの距離で状態を変化する
	virtual void UpdateStateFromDistance(float Distance);
	
	/** 変数 */
	// 知覚を担うコンポーネント
    UPROPERTY(VisibleAnywhere, Category = "AI")
    UAIPerceptionComponent* AIPerception;
    
    // 視覚の設定（距離や角度）
    UPROPERTY(VisibleAnywhere, Category = "AI")
    UAISenseConfig_Sight* SightConfig;
	
	// 距離チェックのタイマー用ハンドル
	FTimerHandle DistanceCheckTimerHandle;
	
	// 敵の状態を表すBB上のキー名
	UPROPERTY(EditAnywhere, Category = "AI|BB")
	FName StateKeyName = TEXT("State");
	
	// プレイヤーを指すBB上のキー名
	UPROPERTY(EditAnywhere, Category = "AI|BB")
	FName TargetActorKeyName = TEXT("TargetActor");
	
	// 戦闘態勢を取る距離か判断するBB上のキー名
	UPROPERTY(EditAnywhere, Category= "AI|BB")
	FName BInCombatRangeKeyName = TEXT("bInCombatRange");
	
	// プレイヤーの周りを動く時の目標地点を表すBB上のキー名
	UPROPERTY(EditAnywhere, Category = "AI|BB")
	FName MoveLocationKeyName = TEXT("MoveLocation");
	
	// キャラから受け取った戦闘態勢を取る距離を保持する
	UPROPERTY(EditAnywhere, Category = "AI|Distance")
	float CombatRange = 400.0f;
	
	// 攻撃をする距離
    UPROPERTY(EditAnywhere, Category = "AI|Distance")
    float AttackRange = 200.0f;
	
	// EEnemyState::Fightingの時の速さ
	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float RepositionMoveSpeed = 200.0f;
	
	// EEnemyState::Chaseの時の速さ
	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float ChaseMoveSpeed = 300.0f;
	
	// EEnemyState::Attackの時の速さ
	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float AttackMoveSpeed = 400.0f;
	
	// BBを取得する
    UFUNCTION()
    UBlackboardComponent* GetBBChecked();
	
private:	
	// 攻撃権を持っているかを記録する変数
	bool bIsHoldingToken = false;	
	
	// 状態による動きの変化	
	void ApplyMovementByState(EEnemyState State);
};
