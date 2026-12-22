// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BaseCombatComponent.h"
#include "DataAsset/PlayerComboDataAsset.h"
#include "DataAsset/PlayerDeathDataAsset.h"
#include "DataAsset/PlayerDodgeDataAsset.h"
#include "DataAsset/PlayerHitReactDataAsset.h"
#include "DataAsset/PlayerGuardDataAsset.h"
#include "Enum/PlayerTypes.h"
#include "PlayerCombatComponent.generated.h"

// 前方宣言
class APlayerCharacter;

// ロックオンボタンを押した時に通知するデリゲート
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLockOnChanged, bool);
// 死亡AM終了を通知するデリゲート
DECLARE_MULTICAST_DELEGATE(FOnDeathSequenceFinished);

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UPlayerCombatComponent : public UBaseCombatComponent
{
	GENERATED_BODY()
	
public:
	// コンストラクタ
	UPlayerCombatComponent();
	
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<APlayerCharacter> PlayerChar;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> RightWeaponMesh;			// 右手の武器のスタティックメッシュ
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> LeftWeaponMesh;			// 左手の武器のスタティックメッシュ
	
	virtual void BeginPlay() override;
	
	// 毎フレーム呼ばれる
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	/* PlayerCharacterで呼ばれる、各ボタンに対応した戦闘用処理関数 */
	// 弱攻撃
	void PerformLightAttack();
	// 強攻撃
	void PerformHeavyAttack();
	// ガード
	void PerformGuard();
	// 回避
	void PerformDodge();
	
	// ガード終わりの処理
	void ReleaseGuard();
	
	/* ロックオン関連の処理 */
	// ロックオン切り替え
	void ToggleLockOn();
	
	// ロックオン開始
	void StartLockOn(AActor* Target);
	
	// ロックオン解除
	void StopLockOn();
	
	// デリゲート
	FOnLockOnChanged OnLockOnChanged;
	
	/** AN、ANSから呼ばれる関数 */
	// コンボの受け付け期間にANSから呼ばれる関数
	UFUNCTION(BlueprintCallable, Category = "Combo")
	void SetCanComboNext(bool bEnable);
	
	// 技の切り替わりのタイミングでANから呼ばれる関数
	UFUNCTION(BlueprintCallable, Category = "Combo")
	void OnAttackEnd();
	
	// 回避による行動キャンセル期間にANSから呼ばれる関数
	UFUNCTION(BlueprintCallable, Category = "Dodge")
	void SetCanDodgeCancel(bool bEnable) { bCanDodgeCancel = bEnable;};
	
	// ドッジが終わったタイミングで呼ばれる関数
	UFUNCTION(BlueprintCallable, Category = "Dodge")
	void OnDodgeEnd();
	
	// 死亡した時の処理
	bool PlayDeathMontage();
	// 死亡AM終了デリゲート
	FOnDeathSequenceFinished OnDeathSequenceFinished;
	
	/* ゲッター関数 */
	FORCEINLINE bool IsPostRigid() const { return bIsPostRigid; }
	FORCEINLINE bool IsDodgeInvincible() const { return bDodgeInvincible; }
	FORCEINLINE bool IsLockedOn() const { return bIsLockedOn; }
	FORCEINLINE AActor* GetLockOnTarget() const { return LockOnTarget.Get(); }
	
	/* セッター関数 */
	FORCEINLINE void SetDodgeInvincible(bool bEnable) { bDodgeInvincible = bEnable; }
	
protected:
	virtual void HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType) override;
	
	void ExecuteAttack();
	
	/* 当たり判定のオーバーライド */
	virtual void StartAttackTrace() override;
	virtual void TickAttackTrace() override;
	virtual void EndAttackTrace() override;
	
	// 攻撃がヒットしたら呼ぶカメラシェイク関数
	void PlayHitCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass);
	// 攻撃がヒットしたら呼ぶヒットストップ関数
	void ApplyHitStop(float HitStopTime);
	
	
	void TraceWeapon(UStaticMeshComponent* WeaponMesh, FName SocketName, FVector& PreviousLocation);
	// 仮：もう一つソケットが必要な時の保持
	FVector PrevLocation_2 = FVector::ZeroVector;
	
	/** コンボシステム用 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	TObjectPtr<UPlayerComboDataAsset> StartComboAsset;					// コンボの最初の技をエディタ側でセットしておく変数
	
	UPROPERTY()
	TObjectPtr<UPlayerComboDataAsset> CurrentComboAsset;				// 今何段目の攻撃アセットが再生されてるかを保持する変数
	
	UPROPERTY(BlueprintReadOnly, Category = "Combo")
	bool bCanComboNext;													// アニメーション側から、次への許可をもらうフラグ
	
	UPROPERTY()
	EQueuedAttackType QueuedAttack = EQueuedAttackType::None;			// 次の攻撃予約
	
	/** ドッジシステム用 */
	UPROPERTY(BlueprintReadOnly, Category = "Dodge")
	bool bCanDodgeCancel = false;										// ドッジで回避キャンセルできるか判断するフラグ
	
	UPROPERTY()
	EDodgeDirection DodgeType = EDodgeDirection::Forward;				// ドッジの方向
	
	/* 各AMが入ったDA */
	// ガード
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DA|Guard")
	TObjectPtr<UPlayerGuardDataAsset> GuardDataAsset;
	// ドッジ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DA|Dodge")
	TObjectPtr<UPlayerDodgeDataAsset> DodgeDataAsset;
	// 被弾時
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DA|HitReact")
	TObjectPtr<UPlayerHitReactDataAsset> HitReactDataAsset;
	// 死亡
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DA|Death")
	TObjectPtr<UPlayerDeathDataAsset> DeathDataAsset;
	
	
	// dodge中に無敵時間になるフラグ
	UPROPERTY(BlueprintReadOnly, Category = "Dodge|Invincible")
	bool bDodgeInvincible = false;
	
	// ヒットストップ時の時間の速度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HitStop")
	float TimeDilation = 0.05f;
	
	// 今の攻撃で使う武器のスタティックメッシュを保持する変数
	UPROPERTY(BlueprintReadOnly, Category = "Attack")
	TObjectPtr<UStaticMeshComponent> ActiveWeaponMesh;
	
	// 現在実行中の攻撃のデータを保持する変数
	UPROPERTY(BlueprintReadOnly, Category = "Attack")
	FComboAttackInfo CurrentAttackInfo;
	
private:
	// 被弾AM終了時に呼ばれる関数
	void OnTakeDamageMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	
	// 後スキ開始
	void StartPostRigid(float Duration);
	
	// 後スキが終わったら呼ばれる関数
	void EndPostRigid();
	
	// ヒットストップが終わったら呼ばれる関数
	void EndHitStop();
	
	// 死亡AMが終了したら呼ばれる関数
	void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	
	// ドッジキャンセル時の処理
	void CancelDodge();
	
	// ロックオンターゲットを検索
	AActor* FindLockOnTarget();
	
	// ロックオンターゲット
	UPROPERTY()
	TWeakObjectPtr<AActor> LockOnTarget;
	// ロックオン中かのフラグ
	bool bIsLockedOn = false;
	// ロックオンターゲットの検索範囲
	UPROPERTY(EditAnywhere, Category = "LockOn")
	float LockOnSearchRadius = 2000.0f;
	
	// アニメーションが終わって硬直中かのフラグ
	bool bIsPostRigid = false;
	
	// 後スキ用のタイマーハンドル
	FTimerHandle RigidTimerHandle;
	
	// ヒットストップ用のタイマーハンドル
	FTimerHandle HitStopTimerHandle;
	
	// 今再生されてる攻撃データを一時的に保持する変数
	UPROPERTY()
	UPlayerComboDataAsset* CurrentAttackData;
	
	// 今再生されてるドッジのデータを一時的に保持する変数
	UPROPERTY()
	UPlayerDodgeDataAsset* CurrentDodgeData;
};
