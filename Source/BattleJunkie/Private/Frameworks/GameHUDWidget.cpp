// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/GameHUDWidget.h"

#include "Characters/EnemyBossCharacter.h"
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
