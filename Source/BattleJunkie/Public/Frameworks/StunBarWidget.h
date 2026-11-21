// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StunBarWidget.generated.h"

class AEnemyBossCharacter;
class UProgressBar;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UStunBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// どのキャラのスタン値を見るか設定
	void SetTargetCharacter(AEnemyBossCharacter* NewTarget);
	
	virtual void NativeDestruct() override;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> StunBar;
	
	// デリゲートに登録する関数
	UFUNCTION()
	void HandleStunValueChanged(float NewStunValue, float MaxStunValue);
	UFUNCTION()
	void HandleDeath();
	
	TWeakObjectPtr<AEnemyBossCharacter> TargetChar;
};
