// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/TitleWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Frameworks/OptionsWidget.h"

void UTitleWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// 各ボタンをクリックした時の処理
	if (StartButton) StartButton->OnClicked.AddDynamic(this, &UTitleWidget::OnStartClicked);
	if (OptionsButton) OptionsButton->OnClicked.AddDynamic(this, &UTitleWidget::OnOptionsClicked);
	
	if (QuitButton) QuitButton->OnClicked.AddDynamic(this, &UTitleWidget::OnQuitClicked);
}

void UTitleWidget::FocusDefaultButton()
{
	// 最初に選ばれてるボタン
	//if (StartButton) StartButton->SetKeyboardFocus();
	
	APlayerController* PC = GetOwningPlayer();
	if (StartButton) StartButton->SetUserFocus(PC);
}

void UTitleWidget::OnStartClicked()
{
	UGameplayStatics::OpenLevel(this, BattleLevelName);
}

void UTitleWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UTitleWidget::OnOptionsClicked()
{
	if (!OptionsWidgetClass || OptionsWidget) return;
	
	APlayerController* PC = GetOwningPlayer();
	if (!PC) return;
	
	OptionsWidget = CreateWidget<UOptionsWidget>(PC, OptionsWidgetClass);
	OptionsWidget->OnOptionsClosed.AddUObject(this, &UTitleWidget::HandleOptionsClosed);
	OptionsWidget->AddToViewport(100);
	OptionsWidget->FocusDefault();
}

void UTitleWidget::HandleOptionsClosed()
{
	if (OptionsWidget)
	{
		OptionsWidget->RemoveFromParent();
		OptionsWidget = nullptr;
	}
	
	if (StartButton)
	{
		StartButton->SetUserFocus(GetOwningPlayer());		// タイトルに焦点を戻す
	}
}
