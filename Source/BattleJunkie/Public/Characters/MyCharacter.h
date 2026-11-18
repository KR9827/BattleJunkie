#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Enum/PlayerTypes.h"
#include "MyCharacter.generated.h"

// 前方宣言
class UInputAction;
class USpringArmComponent;		// TPSに必要な自撮り棒のような役割のアームを使う
class UCameraComponent;
class UPlayerComboDataAsset;
class UPlayerDodgeDataAsset;


UENUM(BlueprintType)
enum class EAttackHitType : uint8
{
	None,
	Tackle		UMETA(DisplayName = "Tackle"),
	Spine		UMETA(DisplayName = "Spine"),
};

UCLASS()
class BATTLEJUNKIE_API AMyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	/** カメラとアームの変数を追加 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	// カメラの感度
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	float CameraRotationSpeed = 1.0f;
	
	/** エディタ側で設定するIAの入れ物 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	UInputAction* LightAttackAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	UInputAction* HeavyAttackAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* DodgeAction;
	
	/** コンボシステム用 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
	UPlayerComboDataAsset* StartComboAsset;							// コンボの最初の技をエディタ側でセットしておく変数
	
	UPROPERTY()
	UPlayerComboDataAsset* CurrentComboAsset;						// 今何段目の攻撃アセットが再生されてるかを保持する変数
	
	UPROPERTY(BlueprintReadOnly, Category = "Combo")
	bool bCanComboNext;												// アニメーション側から、次への許可をもらうフラグ
	
	UPROPERTY()
	EQueuedAttackType QueuedAttack = EQueuedAttackType::None;		// 次の攻撃予約
	
	/** ドッジシステム用 */
	UPROPERTY(BlueprintReadOnly, Category = "Dodge")
	bool bCanDodgeCancel = false;									// ドッジで回避キャンセルできるか判断するフラグ
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodge")
	UPlayerDodgeDataAsset* DodgeDataAsset;							// ドッジのAMが入ったDA
	
	UPROPERTY()
	EDodgeDirection DodgeType = EDodgeDirection::Forward;			// ドッジの方向
	
	/** キーが押された時に実行される関数 */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);	
	void OnLightAttack();
	void OnHeavyAttack();
	void OnDodge();
	
private:
	
	
	// ダメージを受け取る関数
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	// アニメーションが終わって硬直中かのフラグ
	bool bIsPostRigid = false;
	
	// 後スキ用のタイマーハンドル
	FTimerHandle RigidTimerHandle;
	
	// 今再生されてる攻撃データを一時的に保持する変数
	UPROPERTY()
	UPlayerComboDataAsset* CurrentAttackData;
	
	// 今再生されてるドッジのデータを一時的に保持する変数
	UPROPERTY()
	UPlayerDodgeDataAsset* CurrentDodgeData;
	
	// 後スキ開始
	void StartPostRigid(float Duration);
	
	// 後スキが終わったら呼ばれる関数
	void EndPostRigid();
	
	/** 当たり判定用の変数 */	
	// 中心となるボーンの名前
	UPROPERTY(EditAnywhere, Category = "Attack|Collision")
	FName CurrentTackleSocket = NAME_None;
	
	// 前フレームの位置を保持
	FVector PrevLocation = FVector::ZeroVector;
	
	// 攻撃が当たったアクターのリスト
	UPROPERTY()
	TArray<AActor*> AlreadyHitActors;
	
	// ダメージを与える共通処理
	void ApplyDamageToTarget(AActor* Target);

public:	
	// 毎フレーム呼ばれる
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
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
	
	// 攻撃中の浮いてる時にANSから呼ばれる関数
	UFUNCTION(BlueprintCallable, Category = "Attack")
	void SetAttackFlyingMode(bool bEnable);
	
	// ドッジが終わったタイミングで呼ばれる関数
	UFUNCTION(BlueprintCallable, Category = "Dodge")
	void OnDodgeEnd();
	
	// 攻撃の当たり判定開始に呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	void StartAttackWindow(FName SocketName);

	// 毎フレーム
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	void TickAttackWindow(EAttackHitType HitType, float Radius, float HalfHeight);

	// 終わりに呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	void EndAttackWindow();
	
	// タックル攻撃の当たり判定用
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	void TackleAttack(float Radius, float HalfHeight);
	
	// スピン攻撃の当たり判定用
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	void SpineAttack(float Radius, float HalfHeight);
	
	// スタンプ攻撃の当たり判定用
	void StompAttack(float Radius, float HeightLimit);
	
	// MaxHP
   	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
   	float MaxHP = 100.0f;
   	
   	// 今のHP
   	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
   	float CurrentHP = 100.0f;
};
