// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enum/RelativeDirection.h"
#include "Enum/AttackTraceTypes.h"
#include "Enum/HitReactionType.h"
#include "DataAsset/PlayerComboDataAsset.h"
#include "BaseCombatComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BATTLEJUNKIE_API UBaseCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// コンストラクタ
	UBaseCombatComponent();
	
	/* キャッシュ用 */
	UPROPERTY()
	TObjectPtr<ACharacter> OwnerChar;
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	// 被弾した時の処理
    virtual void HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType);
	
	/* ANSで呼ぶ関数 */
	// 攻撃の当たり判定開始に呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	virtual void StartAttackTrace();

	// 毎フレーム呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	virtual void TickAttackTrace();

	// 終わりに呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Attack|Collision")
	virtual void EndAttackTrace();
	
protected:
	virtual void BeginPlay() override;	
	
	// 攻撃がどの方向から当たったか
	ERelativeDirection CalculateDirectionToTarget(AActor* TargetActor);
	
	/** 当たり判定用の変数 */
	// 今フレームの位置を保持
	FVector CurrentLocation = FVector::ZeroVector;
	// 前フレームの位置を保持
	FVector PrevLocation = FVector::ZeroVector;
	
	// 中心となるボーンの名前
	UPROPERTY(BlueprintReadOnly, Category = "Attack|Collision")
	FName CurrentAttackSocket = NAME_None;
	
	// 攻撃が当たったアクターのリスト
	UPROPERTY()
	TArray<AActor*> AlreadyHitActors;
};
