// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/SlateEnums.h"
#include "OptionsWidget.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnOptionsClosed);

class USlider;
class UCheckBox;
class UComboBoxString;
class UButton;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UOptionsWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void FocusDefault();
	
	// 閉じる時に通知するデリゲート
	FOnOptionsClosed OnOptionsClosed;
	
protected:
	virtual void NativeConstruct() override;
	
	// カメラ感度のスライダー
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> CameraSlider;
	// 音量スライダー
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> VolumeSlider;
	// 垂直同期のチェック
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCheckBox> VSyncCheck;
	// FPSの上限値設定
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UComboBoxString> FpsCombo;
	// 戻るボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackButton;
	
	/* 各機能に対する処理 */
	UFUNCTION()
	void OnCameraChanged(float Value);
	UFUNCTION()
	void OnVolumeChanged(float Value);
	UFUNCTION()
	void OnVSyncChanged(bool bChecked);
	UFUNCTION()
	void OnFpsChanged(FString Selected, ESelectInfo::Type Type);
	UFUNCTION()
	void OnBackClicked();
	
};
