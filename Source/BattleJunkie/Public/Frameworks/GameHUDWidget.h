// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameHUDWidget.generated.h"

class ABaseCharacter;
class UHealthBarWidget;
class UStunBarWidget;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API UGameHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetPlayerCharacter(ABaseCharacter* Player);
	void ShowBossBar(ABaseCharacter* Boss);
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHealthBarWidget> PlayerHPBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHealthBarWidget> BossHPBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UStunBarWidget> BossStunBar;
};
