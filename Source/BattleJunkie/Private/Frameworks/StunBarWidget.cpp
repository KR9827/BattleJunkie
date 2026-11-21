// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/StunBarWidget.h"

#include "Characters/EnemyBossCharacter.h"
#include "Components/ProgressBar.h"

void UStunBarWidget::SetTargetCharacter(AEnemyBossCharacter* NewTarget)
{
	// 前に見ていた相手のバインドを外す
	if (AEnemyBossCharacter* Old = TargetChar.Get())
	{
		Old->OnStunValueChange.RemoveDynamic(this, &UStunBarWidget::HandleStunValueChanged);
		Old->OnDeath.RemoveDynamic(this, &UStunBarWidget::HandleDeath);
	}
	
	TargetChar = NewTarget;
	if (!NewTarget) return;
	
	// デリゲートに登録
	NewTarget->OnStunValueChange.AddDynamic(this, &UStunBarWidget::HandleStunValueChanged);
	NewTarget->OnDeath.AddDynamic(this, &UStunBarWidget::HandleDeath);
	
	// 初期表示
	HandleStunValueChanged(NewTarget->GetCurrentStunValue(), NewTarget->GetMaxStunValue());
}


void UStunBarWidget::HandleStunValueChanged(float NewStunValue, float MaxStunValue)
{
	if (StunBar && MaxStunValue > 0.0f)
	{
		StunBar->SetPercent(NewStunValue / MaxStunValue);
	}
}

void UStunBarWidget::HandleDeath()
{
	// 死んだらバーを隠す
	SetVisibility(ESlateVisibility::Collapsed);			// Collapsed：非表示
}

void UStunBarWidget::NativeDestruct()
{
	if (AEnemyBossCharacter* Target = TargetChar.Get())
	{
		Target->OnStunValueChange.RemoveDynamic(this, &UStunBarWidget::HandleStunValueChanged);
		Target->OnDeath.RemoveDynamic(this, &UStunBarWidget::HandleDeath);
	}
	
	Super::NativeDestruct();
}
