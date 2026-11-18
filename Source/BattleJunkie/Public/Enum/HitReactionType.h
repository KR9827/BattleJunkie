#pragma once

#include "CoreMinimal.h"
#include "HitReactionType.generated.h"

UENUM(BlueprintType)
enum class EHitReactionType : uint8
{
	None,				// ノックバックなし（スーパーアーマー、ボス用）
	Light,				// 小ひるみ
	Heavy,				// 大ひるみ
	Knockback,			// 吹っ飛び
	Knockdown,			// ダウン
	//Launch,				// 打ち上げ（のちのち）
	//Stun,				// スタン（のちのち）
	//Takedown,			// フィニッシュ（のちのち）
};