// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/HealthBarWidget.h"

#include "Characters/BaseCharacter.h"
#include "Components/ProgressBar.h"

void UHealthBarWidget::SetTargetCharacter(ABaseCharacter* NewTarget)
{
	// 前に見ていた相手のバインドを外す
	if (ABaseCharacter* Old = TargetCharacter.Get())
	{
		Old->OnHealthChange.RemoveDynamic(this, &UHealthBarWidget::HandleHealthChanged);
		Old->OnDeath.RemoveDynamic(this, &UHealthBarWidget::HandleDeath);
	}
	
	TargetCharacter = NewTarget;
	if (!NewTarget) return;
	
	// デリゲートに登録
	NewTarget->OnHealthChange.AddDynamic(this, &UHealthBarWidget::HandleHealthChanged);
	NewTarget->OnDeath.AddDynamic(this, &UHealthBarWidget::HandleDeath);
	
	// 初期表示
	HandleHealthChanged(NewTarget->GetCurrentHP(), NewTarget->GetMaxHP());
}

void UHealthBarWidget::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	if (HPBar && MaxHealth > 0.0f)
	{
		HPBar->SetPercent(NewHealth / MaxHealth);
	}
}

void UHealthBarWidget::HandleDeath()
{
	// 死んだらバーを隠す(プレイヤー以外ならにしたい)
	SetVisibility(ESlateVisibility::Collapsed);			// 非表示
}

void UHealthBarWidget::NativeDestruct()
{
	if (ABaseCharacter* Target = TargetCharacter.Get())
	{
		Target->OnHealthChange.RemoveDynamic(this, &UHealthBarWidget::HandleHealthChanged);
		Target->OnDeath.RemoveDynamic(this, &UHealthBarWidget::HandleDeath);
	}
	
	Super::NativeDestruct();
}
