// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "Characters/MyCharacter.h"
#include "ANS_AttackCollisionWindow.generated.h"


/**
 * 攻撃の当たり判定を出す期間
 */
UCLASS()
class BATTLEJUNKIE_API UANS_AttackCollisionWindow : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	// 通知の範囲に入った瞬間に呼ばれる関数
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	
	// 通知の範囲に入ってる間更新される関数
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	
	// 通知の範囲から出た瞬間に呼ばれる関数
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	
	/** エディタのタイムライン上で設定できるパラメータ */	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	FName StartSocketName = FName("None");
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	FName EndSocketName = FName("None");
};
