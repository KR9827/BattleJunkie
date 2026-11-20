// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

class UProgressBar;
class ABaseCharacter;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// どのキャラクターのHPを見るか設定する
	void SetTargetCharacter(ABaseCharacter* NewTarget);
	
protected:
	virtual void NativeDestruct() override;
	
	UPROPERTY(meta = (BindWidget))		// BindWidget：同じ名前・同じ型の部品がこの変数と結びつく
	TObjectPtr<UProgressBar> HPBar;
	
	// デリゲートに登録する関数
	UFUNCTION()
	void HandleHealthChanged(float NewHealth, float MaxHealth);
	UFUNCTION()
	void HandleDeath();
	
	TWeakObjectPtr<ABaseCharacter> TargetCharacter;		// 寿命関係なく見る関係だから
};
