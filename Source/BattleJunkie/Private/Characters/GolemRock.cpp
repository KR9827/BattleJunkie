// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/GolemRock.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"


AGolemRock::AGolemRock()
{
	PrimaryActorTick.bCanEverTick = false;
	
	// 当たり判定の設定
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	SetRootComponent(CollisionComponent);
	
	// 見た目の設定
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(CollisionComponent);									// 子コンポーネントにする
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);				// メッシュでは衝突判定を行わない
	
	// 移動の設定
	ProjectileMoveComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMoveComponent"));
	ProjectileMoveComponent->SetUpdatedComponent(CollisionComponent);		    // どのコンポーネントを移動させるかを指定
	ProjectileMoveComponent->InitialSpeed = 0.0f;								// 初速
	ProjectileMoveComponent->MaxSpeed = 3000.0f;								// 最大スピード
	ProjectileMoveComponent->ProjectileGravityScale = 1.0f;						// 重力
	ProjectileMoveComponent->bRotationFollowsVelocity = true;					// 進行方向に回転
}

void AGolemRock::Launch(const FVector& Velocity, float InDamage, AActor* InThrower)
{
	Damage = InDamage;
	
	// 投げた本人に当たらないようにする
	if (InThrower)
	{
		CollisionComponent->IgnoreActorWhenMoving(InThrower, true);
	}
	
	// 飛行開始
	ProjectileMoveComponent->Velocity = Velocity;
	ProjectileMoveComponent->Activate(true);
	
	// 一定時間で消滅
	SetLifeSpan(LifeTime);
}
