// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_AttackFlyingWindow.generated.h"

/**
 * 攻撃のルートモーションで浮いてる時間はFlyingにする
 */
UCLASS()
class BATTLEJUNKIE_API UANS_AttackFlyingWindow : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	// 通知の範囲に入った瞬間に呼ばれる関数
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	
	// 通知の範囲から出た瞬間に呼ばれる関数
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
