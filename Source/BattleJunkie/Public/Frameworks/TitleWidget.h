// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TitleWidget.generated.h"

class UButton;
class UOptionsWidget;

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
	// オプション画面を開くボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> OptionsButton;
	// ゲームを終わるボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;
	
	// オプションのクラス
	UPROPERTY(EditAnywhere, Category = "Title|Options")
	TSubclassOf<UOptionsWidget> OptionsWidgetClass;
	
	// オプション画面のwidget
	UPROPERTY()
	TObjectPtr<UOptionsWidget> OptionsWidget;
	
	// 遷移する戦闘用レベルの名前
	UPROPERTY(EditAnywhere, Category = "LevelName")
	FName BattleLevelName = FName("Battle");
	
	UFUNCTION()
	void OnStartClicked();
	UFUNCTION()
	void OnQuitClicked();
	UFUNCTION()
	void OnOptionsClicked();
	
	// オプション画面を閉じる通知来た時に呼ばれる処理
	void HandleOptionsClosed();
};
