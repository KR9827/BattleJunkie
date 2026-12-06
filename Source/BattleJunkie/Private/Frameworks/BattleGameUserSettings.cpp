// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BattleGameUserSettings.h"

UBattleGameUserSettings::UBattleGameUserSettings()
{
	CameraSensitivity = 1.0f;
	MasterVolume = 1.0f;
}

UBattleGameUserSettings* UBattleGameUserSettings::Get()
{
	return GEngine ? Cast<UBattleGameUserSettings>(GEngine->GetGameUserSettings()) : nullptr;
}

void UBattleGameUserSettings::SetToDefaults()
{
	Super::SetToDefaults();
	
	CameraSensitivity = 1.0f;
	MasterVolume = 1.0f;
}
