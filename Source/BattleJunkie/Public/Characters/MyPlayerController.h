// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

// 前方宣言
class UInputMappingContext;
class UGameHUDWidget;
class UBattleMenuWidget;
class UInputAction;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	void ClosePauseMenu();
	
protected:
	virtual void BeginPlay() override;	
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;
	
	// ポーズを押した時の処理
	void OnPausePressed();
	
	// リザルトメニューを表示する処理
	//void ShowResultMenu(bool bCleared);
	UFUNCTION()
	void HandleResultRequested(bool bCleared);
	
	// 戦闘開始時にHPバーとスタン値バーを表示する関数
	void HandleBattleStarted();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UGameHUDWidget> HUDWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UGameHUDWidget> HUDWidget;
	
	TWeakObjectPtr<AActor> CachedPawn;
	
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UBattleMenuWidget> PauseMenuClass;
	
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UBattleMenuWidget> ResultMenuClass;
	
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UBattleMenuWidget> GameOverMenuClass;
	
	UPROPERTY()
	TObjectPtr<UBattleMenuWidget> PauseMenu;
	
	UPROPERTY()
	TObjectPtr<UBattleMenuWidget> ResultMenu;
	
	/* エディタ側で設定するIAの入れ物 */
	// ポーズボタン
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UInputAction> PauseAction;	
};
