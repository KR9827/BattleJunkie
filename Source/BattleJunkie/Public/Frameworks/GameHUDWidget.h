// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameHUDWidget.generated.h"

class ABaseCharacter;
class UHealthBarWidget;
class UStunBarWidget;
class ABattleGameMode;
class UTextBlock;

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
	
	void BindToGameMode(ABattleGameMode* GM);
	
protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountdownText;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TimeText;
	
	// カウントダウン処理
	UFUNCTION()
	void HandleCountdown(int32 Count);
	
	// カウントダウンを隠す関数
	void HideCountdown();
	
	// ゲームモードのポインタ
	TWeakObjectPtr<ABattleGameMode> GameMode;
	// タイマーハンドル
	FTimerHandle HideCountdownHandle;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHealthBarWidget> PlayerHPBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHealthBarWidget> BossHPBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UStunBarWidget> BossStunBar;
};
