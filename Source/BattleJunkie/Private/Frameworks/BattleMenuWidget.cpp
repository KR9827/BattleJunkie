// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BattleMenuWidget.h"

#include "Characters/MyPlayerController.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Frameworks/BattleGameMode.h"

void UBattleMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// 各ボタンをクリックした時の処理を登録
	if (ResumeButton) ResumeButton->OnClicked.AddDynamic(this, &UBattleMenuWidget::OnResumeClicked);
	if (RetryButton) RetryButton->OnClicked.AddDynamic(this, &UBattleMenuWidget::OnRetryClicked);
	if (TitleButton) TitleButton->OnClicked.AddDynamic(this, &UBattleMenuWidget::OnTitleClicked);
}

void UBattleMenuWidget::FocusDefaultButton()
{
	UE_LOG(LogTemp, Warning, TEXT("FocusDefaultButton: Resume=%d Retry=%d"), ResumeButton != nullptr, RetryButton != nullptr);
	// 最初に選ばれてるボタン
	//if (ResumeButton) ResumeButton->SetKeyboardFocus();
	//else if (RetryButton) RetryButton->SetKeyboardFocus();
	
	APlayerController* PC = GetOwningPlayer();
	if (ResumeButton) ResumeButton->SetUserFocus(PC);
	else if (RetryButton) RetryButton->SetUserFocus(PC);
}

void UBattleMenuWidget::SetClearTime(float Seconds)
{
	if (TimeText)
	{
		TimeText->SetText(ABattleGameMode::FormatTime(Seconds));
	}
}

void UBattleMenuWidget::OnResumeClicked()
{
	if (AMyPlayerController* PC = GetOwningPlayer<AMyPlayerController>())
	{
		PC->ClosePauseMenu();
	}
}

void UBattleMenuWidget::OnRetryClicked()
{
	if (ABattleGameMode* GM = GetWorld()->GetAuthGameMode<ABattleGameMode>())
	{
		GM->RetryBattle();
	}
}

void UBattleMenuWidget::OnTitleClicked()
{
	if (ABattleGameMode* GM = GetWorld()->GetAuthGameMode<ABattleGameMode>())
	{
		GM->ReturnToTitle();
	}
}
