// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/GolemRock.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Interfaces/DamageableInterface.h"
#include "Enum/HitReactionType.h"
#include "Kismet/GameplayStatics.h"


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
	ProjectileMoveComponent->InitialSpeed = 0.0f;									// 初速
	ProjectileMoveComponent->MaxSpeed = 3000.0f;									// 最大スピード
	ProjectileMoveComponent->ProjectileGravityScale = 1.0f;							// 重力
	ProjectileMoveComponent->bRotationFollowsVelocity = true;						// 進行方向に回転
}

void AGolemRock::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AGolemRock::OnRockOverlap);		// 別のコンポーネントまたはアクターと重なり始めた瞬間に呼ばれるデリゲートに関数を登録
	CollisionComponent->OnComponentHit.AddDynamic(this, &AGolemRock::OnRockHit);					// Block設定のものにぶつかった瞬間に呼ばれるデリゲートに関数を登録
}

void AGolemRock::Launch(const FVector& Velocity, float InDamage, AActor* InThrower, EHitReactionType ReactionType)
{
	Damage = InDamage;
	HitReaction = ReactionType;
	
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

void AGolemRock::OnRockOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHasLanded) return;
	if (!OtherActor || OtherActor == this) return;
	if (OtherActor == GetInstigator()) return;				// 投げた本人に反応して消えるのを防ぐ（SpawnRockで設定したParams.Instigator=EnemyBossChar）
	
	if (OtherActor->Implements<UDamageableInterface>())
	{
		IDamageableInterface::Execute_ApplyDamage(OtherActor, Damage, 0.0f, GetInstigator(), HitReaction);			// インターフェースでダメージを与える
		Destroy();			// プレイヤーに当たったら即消える
	}
	
	// ヒットSE
	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetInstigator()->GetActorLocation());
	}
}

void AGolemRock::OnRockHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// 既に地面についてたら読まない
	if (bHasLanded) return;
	bHasLanded = true;
	
	// 着地後は判定を切る
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	// 設定した時間経ったら消す
	SetLifeSpan(GroundRemainTime);
}