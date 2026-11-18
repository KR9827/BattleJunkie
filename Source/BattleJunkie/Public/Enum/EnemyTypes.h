#pragma once

#include "CoreMinimal.h"
#include "EnemyTypes.generated.h"

UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	Idle		UMETA(DisplayName = "Idle"),
	Chase		UMETA(DisplayName = "Chase"),
	Fighting	UMETA(DisplayName = "Fighting"),
	Attacking	UMETA(DisplayName = "Attacking"),
	TakeHit		UMETA(DisplayName = "TakeHit"),
	Down		UMETA(DisplayName = "Down"),
	Recovery	UMETA(DisplayName = "Recovery"),
	Dead		UMETA(DisplayName = "Dead"),
};

UENUM(BlueprintType)
enum class EBossEnemyState : uint8
{
	Idle			UMETA(DisplayName = "Idle"),
	Chase			UMETA(DisplayName = "Chase"),
	Combat			UMETA(DisplayName = "Combat"),
	Reposition		UMETA(DisplayName = "Reposition"),
	Attack			UMETA(DisplayName = "Attacking"),
	SkillAttack		UMETA(DisplayName = "SkillAttack"),
	SpecialAttack	UMETA(DisplayName = "SpecialAttack"),
	Recovery		UMETA(DisplayName = "Recovery"),
	Stagger			UMETA(DisplayName = "Stagger"),
	Stun			UMETA(DisplayName = "Stun"),
	Dead			UMETA(DisplayName = "Dead"),
};

UENUM(BlueprintType)
enum class EEnemyAttackType : uint8
{
	None,
	CloseRange		UMETA(DisplayName = "CloseRange"),
	MiddleRange		UMETA(DisplayName = "MiddleRange"),
	LongRange		UMETA(DisplayName = "LongRange"),
};