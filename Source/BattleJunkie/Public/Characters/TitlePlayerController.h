// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TitlePlayerController.generated.h"

class UTitleWidget;

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API ATitlePlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "UI|Class")
	TSubclassOf<UTitleWidget> TitleWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UTitleWidget> TitleWidget;
};
