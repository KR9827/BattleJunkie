// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/OptionsWidget.h"
#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "Frameworks/BattleGameUserSettings.h"

void UOptionsWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	UBattleGameUserSettings* S = UBattleGameUserSettings::Get();
	if (!S) return;
	
	// 現在地を画面に反映
	CameraSlider->SetValue(S->GetCameraSensitivity());
	VolumeSlider->SetValue(S->GetMasterVolume());
	VSyncCheck->SetIsChecked(S->IsVSyncEnabled());
	
	// FPS上限の選択肢（0 = 無制限）
	FpsCombo->ClearOptions();
	for (const TCHAR* Opt : { TEXT("30"), TEXT("60"), TEXT("120"), TEXT("144"), TEXT("無制限")})
	{
		FpsCombo->AddOption(Opt);
	}
	const int32 Limit = FMath::RoundToInt(S->GetFrameRateLimit());
	FpsCombo->SetSelectedOption(Limit <= 0 ? TEXT("無制限") : FString::FromInt(Limit));
	
	// 変更時の処理を登録
	CameraSlider->OnValueChanged.AddDynamic(this, &UOptionsWidget::OnCameraChanged);
	VolumeSlider->OnValueChanged.AddDynamic(this, &UOptionsWidget::OnVolumeChanged);
	VSyncCheck->OnCheckStateChanged.AddDynamic(this, &UOptionsWidget::OnVSyncChanged);
	FpsCombo->OnSelectionChanged.AddDynamic(this, &UOptionsWidget::OnFpsChanged);
	BackButton->OnClicked.AddDynamic(this, &UOptionsWidget::OnBackClicked);
}

void UOptionsWidget::OnCameraChanged(float Value)
{
	if (UBattleGameUserSettings* S = UBattleGameUserSettings::Get())
	{
		S->SetCameraSensitivity(Value);
	}
}

void UOptionsWidget::OnVolumeChanged(float Value)
{
	if (UBattleGameUserSettings* S = UBattleGameUserSettings::Get())
	{
		//S->GetCameraSensitivity();
	}
}

void UOptionsWidget::OnVSyncChanged(bool bChecked)
{
	if (UBattleGameUserSettings* S = UBattleGameUserSettings::Get())
	{
		S->SetVSyncEnabled(bChecked);
		S->ApplySettings(false);
		
		// デバログ
		const bool bCurrentVSync = S->IsVSyncEnabled();
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("VSync：%s"), bCurrentVSync ? TEXT("ON") : TEXT("OFF")));
	}
}

void UOptionsWidget::OnFpsChanged(FString Selected, ESelectInfo::Type Type)
{
	if (Type == ESelectInfo::Direct) return;		// 初期表示のセットでは処理しない
	if (UBattleGameUserSettings* S = UBattleGameUserSettings::Get())
	{
		S->SetFrameRateLimit(Selected == TEXT("無制限") ? 0.0f : FCString::Atof(*Selected));
		S->ApplySettings(false);
	}
}

void UOptionsWidget::OnBackClicked()
{
	// 戻るときに設定値を保存する
	if (UBattleGameUserSettings* S = UBattleGameUserSettings::Get())
	{
		S->SaveSettings();
	}
	OnOptionsClosed.Broadcast();
}

void UOptionsWidget::FocusDefault()
{
	if (CameraSlider)
	{
		CameraSlider->SetUserFocus(GetOwningPlayer());
	}
}
