// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TitlePlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Frameworks/TitleWidget.h"

void ATitlePlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (TitleWidgetClass)
	{
		TitleWidget = CreateWidget<UTitleWidget>(this, TitleWidgetClass);
		if (!TitleWidget)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("TitleWidgetがnullptr！"));
			return;
		}
		
		TitleWidget->AddToViewport();
		
		FInputModeUIOnly Mode;
		Mode.SetWidgetToFocus(TitleWidget->TakeWidget());
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(Mode);
		bShowMouseCursor = true;
		
		TitleWidget->FocusDefaultButton();			// パッド用フォーカス
	}
}
