// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "BattleGameUserSettings.generated.h"

/**
 * 
 */
UCLASS(config = GameUserSettings, configdonotcheckdefaults)
class BATTLEJUNKIE_API UBattleGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
	
public:
	UBattleGameUserSettings();
	
	// どこからでも取得出来るようにする
	static UBattleGameUserSettings* Get();
	
	// ゲッター関数
	FORCEINLINE float GetCameraSensitivity() const { return CameraSensitivity; }
	FORCEINLINE float GetMasterVolume() const { return MasterVolume; }
	
	// セッター関数
	FORCEINLINE void SetCameraSensitivity(float NewValue) { CameraSensitivity = FMath::Clamp(NewValue, 0.1f, 3.0f); }
	FORCEINLINE void SetMasterVolume(float NewValue) { MasterVolume = FMath::Clamp(NewValue, 0.0f, 1.0f); }
	
	// 初期値に戻す
	virtual void SetToDefaults() override;
	
protected:
	UPROPERTY(Config)
	float CameraSensitivity = 1.0f;
	
	UPROPERTY(Config)
	float MasterVolume = 1.0f;
};
