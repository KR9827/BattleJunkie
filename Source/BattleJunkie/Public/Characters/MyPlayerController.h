// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

// 前方宣言
class UInputMappingContext;
class UGameHUDWidget;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;	
	virtual void OnPossess(APawn* InPawn) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UGameHUDWidget> HUDWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UGameHUDWidget> HUDWidget;
};
