// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enum/HitReactionType.h"
#include "GameFramework/Actor.h"
#include "GolemRock.generated.h"

enum class EHitReactionType : uint8;
class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class BATTLEJUNKIE_API AGolemRock : public AActor
{
	GENERATED_BODY()
	
public:	
	AGolemRock();
	
	void Launch(const FVector& Velocity, float InDamage, AActor* InThrower, EHitReactionType ReactionType);

protected:
	virtual void BeginPlay() override;
	
	// プレイヤーなどに重なった時
	UFUNCTION()
	void OnRockOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	// 地面にぶつかったとき
	UFUNCTION()
	void OnRockHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
	// 地面に当たってから消えるまでの時間
	UPROPERTY(EditAnywhere, Category = "Attack|Rock")
	float GroundRemainTime = 3.0f;
	
	// 既に着地したか
	bool bHasLanded = false;
	
	// ヒットリアクションを保持する
	EHitReactionType HitReaction = EHitReactionType::None;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> CollisionComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMoveComponent;
	
	// ダメージの値を受け取る関数
	float Damage = 0.0f;
	
	// スポーンしてから消えるまでの時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Time")
	float LifeTime = 10.0f;
	
	// ヒットSE
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	TObjectPtr<USoundBase> HitSound = nullptr;
};
