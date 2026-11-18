#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_DodgeCancelWindow.generated.h"

/**
 * 回避によるキャンセルを許可する時間を決めて通知するクラス
 */
UCLASS()
class BATTLEJUNKIE_API UANS_DodgeCancelWindow : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	// 通知の範囲に入った瞬間に呼ばれる関数
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	
	// 通知の範囲から出た瞬間に呼ばれる関数
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
