// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GolemRock.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class BATTLEJUNKIE_API AGolemRock : public AActor
{
	GENERATED_BODY()
	
public:	
	AGolemRock();
	
	void Launch(const FVector& Velocity, float InDamage, AActor* InThrower);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> CollisionComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMoveComponent;
	
	float Damage = 0.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Time")
	float LifeTime = 10.0f;
};
