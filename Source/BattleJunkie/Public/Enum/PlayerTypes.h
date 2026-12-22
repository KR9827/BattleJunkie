#pragma once

#include "CoreMinimal.h"
#include "PlayerTypes.generated.h"

UENUM(BlueprintType)
enum class EPlayerState : uint8							// プレイヤーの状態
{
	Idle			UMETA(DisplayName = "Idle"),
	Attacking		UMETA(DisplayName = "Attacking"),
	Guarding		UMETA(DisplayName = "Guarding"),
	Dodging			UMETA(DisplayName = "Dodging"),
	PostRigid		UMETA(DisplayName = "PostRigid"),
	TakeHit			UMETA(DisplayName = "TakeHit"),
	Down			UMETA(DisplayName = "Down"),
	Recovered		UMETA(DisplayName = "Recovered"),
	Dead			UMETA(DisplayName = "Dead"),
};

UENUM(BlueprintType)
enum class EQueuedAttackType : uint8					// 攻撃の種類
{
	None			UMETA(DisplayName = "None"),
	Light			UMETA(DisplayName = "Light"),
	Heavy			UMETA(DisplayName = "Heavy"),
};

UENUM(BlueprintType)
enum class EAttackHand : uint8							// 攻撃する手
{
	Right			UMETA(DisplayName = "Right"),
	Left			UMETA(DisplayName = "Left"),
	Both			UMETA(DisplayName = "Both"),
};

UENUM(BlueprintType)
enum class EDodgeDirection : uint8						// 回避の方向
{
	Forward			UMETA(DisplayName = "Forward"),
	Back			UMETA(DisplayName = "Back"),
	Left			UMETA(DisplayName = "Left"),
	Right			UMETA(DisplayName = "Right"),
};