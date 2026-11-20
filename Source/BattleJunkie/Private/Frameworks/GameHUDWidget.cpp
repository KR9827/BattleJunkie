// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/GameHUDWidget.h"

#include "Frameworks/HealthBarWidget.h"

void UGameHUDWidget::SetPlayerCharacter(ABaseCharacter* Player)
{	
	if (!PlayerHPBar) return;
	
	PlayerHPBar->SetTargetCharacter(Player);
	PlayerHPBar->SetVisibility(ESlateVisibility::Visible);
}

void UGameHUDWidget::ShowBossBar(ABaseCharacter* Boss)
{
	UE_LOG(LogTemp, Warning, TEXT("ShowBossBarが呼ばれた！"));

	UE_LOG(LogTemp, Warning, TEXT("BossHPBar: %s"),BossHPBar ? TEXT("Valid") : TEXT("Null"));
	
	if (!BossHPBar) return;
	
	BossHPBar->SetTargetCharacter(Boss);
	BossHPBar->SetVisibility(ESlateVisibility::Visible);
}
