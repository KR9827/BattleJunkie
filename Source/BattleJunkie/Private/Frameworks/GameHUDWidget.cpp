// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/GameHUDWidget.h"

#include "Characters/EnemyBossCharacter.h"
#include "Components/TextBlock.h"
#include "Frameworks/BattleGameMode.h"
#include "Frameworks/HealthBarWidget.h"
#include "Frameworks/StunBarWidget.h"

void UGameHUDWidget::SetPlayerCharacter(ABaseCharacter* Player)
{	
	if (!PlayerHPBar) return;
	
	PlayerHPBar->SetTargetCharacter(Player);
	PlayerHPBar->SetVisibility(ESlateVisibility::Visible);
}

void UGameHUDWidget::ShowBossBar(ABaseCharacter* Boss)
{
	if (!BossHPBar || !BossStunBar) return;
	
	BossHPBar->SetTargetCharacter(Boss);
	BossHPBar->SetVisibility(ESlateVisibility::Visible);
	
	AEnemyBossCharacter* BossChar = Cast<AEnemyBossCharacter>(Boss);
	BossStunBar->SetTargetCharacter(BossChar);
	BossStunBar->SetVisibility(ESlateVisibility::Visible);
}

void UGameHUDWidget::BindToGameMode(ABattleGameMode* GM)
{
	GameMode = GM;
	if (GM)
	{
		// デリゲートを登録
		GM->OnCountdownChanged.AddDynamic(this, &UGameHUDWidget::HandleCountdown);
	}
	
	if (CountdownText)
	{
		CountdownText->SetVisibility(ESlateVisibility::Collapsed);		// 非表示
	}
}


void UGameHUDWidget::HandleCountdown(int32 Count)
{
	if (!CountdownText) return;
	
	CountdownText->SetVisibility(ESlateVisibility::HitTestInvisible);		// 入力受付なしで表示
	CountdownText->SetText(Count > 0 ? FText::AsNumber(Count) : FText::FromString(TEXT("START")));
	
	// Startは1秒だけ残す
	if (Count <= 0)
	{
		GetWorld()->GetTimerManager().SetTimer(
			HideCountdownHandle,
			this,
			&UGameHUDWidget::HideCountdown,
			1.0f,
			false
		);
	}
}

void UGameHUDWidget::HideCountdown()
{
	if (CountdownText)
	{
		CountdownText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UGameHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if (ABattleGameMode* GM = GameMode.Get())
	{
		if (TimeText)
		{
			TimeText->SetText(ABattleGameMode::FormatTime(GM->GetElapsedTime()));		// static関数の場合、この書き方だと見る人に伝わりやすい
		}
	}
}
