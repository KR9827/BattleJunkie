// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TitleWidget.generated.h"

class UButton;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UTitleWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// 最初にフォーカスをあてる処理
	void FocusDefaultButton();
	
protected:
	virtual void NativeConstruct() override;
	
	// ゲーム開始のボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> StartButton;
	// ゲームを終わるボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;
	
	// 遷移する戦闘用レベルの名前
	UPROPERTY(EditAnywhere, Category = "LevelName")
	FName BattleLevelName = FName("Battle");
	
	UFUNCTION()
	void OnStartClicked();
	UFUNCTION()
	void OnQuitClicked();
};
