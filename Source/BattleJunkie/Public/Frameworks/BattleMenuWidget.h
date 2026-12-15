// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BattleMenuWidget.generated.h"

class UButton;
class UTextBlock;
class UOptionsWidget;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UBattleMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetClearTime(float Seconds);
	
	// 最初にフォーカスをあてる処理
	void FocusDefaultButton();
	
protected:
	virtual void NativeConstruct() override;
	
	// 再開ボタン
	UPROPERTY(meta = (BindWidgetOptional))			// BindWidgetOptional：widgetに存在しない場合にコンパイルエラーを避けれる
	TObjectPtr<UButton> ResumeButton;
	// リトライボタン
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> RetryButton;
	// オプション画面を開くボタン
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> OptionsButton;
	// タイトル戻るボタン
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> TitleButton;
	// 結果の時間を表示するテキスト
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TimeText;
	
	// オプションのクラス
	UPROPERTY(EditAnywhere, Category = "Options")
	TSubclassOf<UOptionsWidget> OptionsWidgetClass;
	
	// オプション画面のwidget
	UPROPERTY()
	TObjectPtr<UOptionsWidget> OptionsWidget;
	
	UFUNCTION()
	void OnResumeClicked();
	UFUNCTION()
	void OnRetryClicked();
	UFUNCTION()
	void OnOptionsClicked();
	UFUNCTION()
	void OnTitleClicked();
	
	// オプション画面を閉じる通知来た時に呼ばれる処理
	void HandleOptionsClosed();
};
