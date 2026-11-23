#include "Characters/MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Characters/BaseCharacter.h"
#include "Characters/EnemyBossCharacter.h"
#include "Frameworks/BattleGameMode.h"
#include "Frameworks/GameHUDWidget.h"
#include "Kismet/GameplayStatics.h"

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();								// 親クラスのBeginPlayを必ず呼ぶ
	
	// ローカルプレイヤーのオブジェクトを取得
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		// EnhancedInputを管理するサブシステムを取得
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			if (DefaultMappingContext)		// Nullチェック
			{
				// サブシステムにIMCを登録する（優先度は0番）
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AMyPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	// HUDを1回だけ作る
	if (!HUDWidget && HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UGameHUDWidget>(this, HUDWidgetClass);
		
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
	
	// カウントダウンの情報をセット
	if (HUDWidget)
	{
		ABattleGameMode* BattleGameMode = Cast<ABattleGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
		if (BattleGameMode)
		{
			HUDWidget->BindToGameMode(BattleGameMode);
		}
	}
	
	// プレイヤー情報をセット
	if (HUDWidget)
	{
		if (ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(InPawn))
		{			
			HUDWidget->SetPlayerCharacter(PlayerCharacter);
		}
	}
	
	// --------------------------------
	// 仮処理：ボスのHPバーもとりあえず出す
	// --------------------------------
	if (HUDWidget)
	{
		AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyBossCharacter::StaticClass()));
		if (!Boss) return;
		
		HUDWidget->ShowBossBar(Boss);
	}
}
