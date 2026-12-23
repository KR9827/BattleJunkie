#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "InputActionValue.h"
#include "Enum/PlayerTypes.h"
#include "PlayerCharacter.generated.h"

// 前方宣言
class USpringArmComponent;		// TPSに必要な自撮り棒のような役割のアームを使う
class UCameraComponent;
class UInputAction;
class UPlayerCombatComponent;
class UMotionWarpingComponent;

// 死亡AM中にABPに通知するデリゲート
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathPoseCaptured);

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	// コンストラクタ
	APlayerCharacter();
	
	// CombatComponentのゲッターをオーバーライド
	virtual UBaseCombatComponent* GetCombatComponent() const override;
	
	// プレイヤーの状態を変更する関数
	UFUNCTION(BlueprintCallable, Category = "State")
	void ChangePlayerState(EPlayerState NewState);
	
	// ロックオンしてる時の処理
	void UpdateLockOnCamera(AActor* Target, float DeltaTime);
	
	// 死亡した姿勢を保存するために通知する関数
	void DeathPoseCaptured();
	// デリゲート
	UPROPERTY(BlueprintAssignable)
	FOnDeathPoseCaptured OnDeathPoseCaptured;
	
	/* ゲッター関数 */
	UFUNCTION(BlueprintCallable, Category = "State")
	FORCEINLINE EPlayerState GetCurrentPlayerState() const { return CurrentPlayerState; }
	FORCEINLINE FVector GetMoveInput() const { return MoveInput; }
	
protected:
	// ゲーム開始時に呼ばれる関数
	virtual void BeginPlay() override;
	
	// キー入力用
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	/** キーが押された時に実行される関数 */
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
	void OnGuardStarted();
	void OnGuardReleased();
    void OnDodge();
    void OnLightAttack();
	void OnHeavyAttack();
	void OnLockOn();
	
	// 死亡時の処理
	UFUNCTION()
	void OnPlayerDeath();
	// 死亡AM終了を受け取った時の処理
	void OnDeathMontageFinished();
	
	// 状態によって速度を変更する
	void ApplyMovementByState(EPlayerState NewState);
	
	/* コンポーネント */
	// MotionWarping
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionWarp")
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;
	
	// プレイヤー専用の戦闘コンポーネント
    UPROPERTY(visibleAnywhere, BlueprintReadOnly, Category = "Combat")
    TObjectPtr<UPlayerCombatComponent> PlayerCombatComponent;
	
	/** カメラとアームの変数を追加 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> FollowCamera;
	
	// カメラの感度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float CameraRotationSpeed = 1.0f;	
	
	// プレイヤーの状態を保持する変数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enum")
	EPlayerState CurrentPlayerState = EPlayerState::Idle;
	
	/** エディタ側で設定するIAの入れ物 */	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;												// 移動IA
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction;												// カメラ移動IA
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* GuardAction;												// ガードIA
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* DodgeAction;												// 回避IA
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LightAttackAction;										// 弱攻撃IA
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* HeavyAttackAction;										// 強攻撃IA
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LockOnAction;												// ロックオンIA
	
	// 移動の入力方向を保持する変数
	FVector MoveInput;	
	
	/* 各移動速度 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Speed|Run")
	float RunSpeed = 400.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Speed|Guard")
	float GuardSpeed = 100.0f;
};
