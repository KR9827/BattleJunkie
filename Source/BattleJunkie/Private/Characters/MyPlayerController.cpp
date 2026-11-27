#include "Characters/MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Characters/BaseCharacter.h"
#include "Characters/EnemyBossCharacter.h"
#include "Frameworks/BattleGameMode.h"
#include "Frameworks/BattleMenuWidget.h"
#include "Frameworks/GameHUDWidget.h"
#include "Kismet/GameplayStatics.h"

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();								// 親クラスのBeginPlayを必ず呼ぶ
	
	// リトライ、タイトルから戻った時の状態を初期化
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
	UGameplayStatics::SetGamePaused(this, false);
	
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
	
	if (ABattleGameMode* GM = GetWorld()->GetAuthGameMode<ABattleGameMode>())
	{
		GM->OnResultRequested.AddDynamic(this, &AMyPlayerController::HandleResultRequested);
	}
}

void AMyPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	CachedPawn = InPawn;
	
	ABattleGameMode* BattleGameMode = Cast<ABattleGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	
	// HUDを1回だけ作る
	if (!HUDWidget && HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UGameHUDWidget>(this, HUDWidgetClass);
		
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
		
		// デリゲートに登録
		if (BattleGameMode)
		{
			BattleGameMode->OnBattleStarted.AddUObject(this, &AMyPlayerController::HandleBattleStarted);
		}
	}
	
	// カウントダウンの情報をセット
	if (HUDWidget)
	{
		if (BattleGameMode)
		{
			HUDWidget->BindToGameMode(BattleGameMode);
		}
	}
}

void AMyPlayerController::HandleBattleStarted()
{
	// プレイヤー情報をセット
	if (HUDWidget)
	{
		if (ABaseCharacter* PlayerCharacter = Cast<ABaseCharacter>(CachedPawn.Get()))
		{			
			HUDWidget->SetPlayerCharacter(PlayerCharacter);
		}
	}
	
	// ボスのHPバー出す
	if (HUDWidget)
	{
		AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), AEnemyBossCharacter::StaticClass()));
		if (!Boss) return;
		
		HUDWidget->ShowBossBar(Boss);
	}
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EIC) return;
	
	if (PauseAction)
	{
		EIC->BindAction(PauseAction, ETriggerEvent::Started, this, &AMyPlayerController::OnPausePressed);
	}
}

void AMyPlayerController::OnPausePressed()
{
	// 既に開いている場合は閉じる
	if (PauseMenu)
	{
		ClosePauseMenu();
		return;
	}
	
	// 戦闘中だけポーズできる
	ABattleGameMode* GM = GetWorld()->GetAuthGameMode<ABattleGameMode>();
	if (!GM || GM->GetBattlePhase() != EBattlePhase::Playing || !PauseMenuClass) return;
	
	PauseMenu = CreateWidget<UBattleMenuWidget>(this, PauseMenuClass);
	if (!PauseMenu) return;
	
	PauseMenu->AddToViewport(100);
	
	UGameplayStatics::SetGamePaused(this, true);
	
	FInputModeGameAndUI Mode;
	Mode.SetWidgetToFocus(PauseMenu->TakeWidget());
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(Mode);
	bShowMouseCursor = true;
	
	PauseMenu->FocusDefaultButton();			// パッド用フォーカス
}

void AMyPlayerController::ClosePauseMenu()
{
	if (PauseMenu)
	{
		PauseMenu->RemoveFromParent();
		PauseMenu = nullptr;
	}
	
	UGameplayStatics::SetGamePaused(this, false);
	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}

void AMyPlayerController::HandleResultRequested(bool bCleared)
{
	TSubclassOf<UBattleMenuWidget> Cls = bCleared ? ResultMenuClass : GameOverMenuClass;
	if (!Cls) return;
	
	ResultMenu = CreateWidget<UBattleMenuWidget>(this, Cls);
	if (bCleared)
	{
		if (ABattleGameMode* GM = GetWorld()->GetAuthGameMode<ABattleGameMode>())
		{
			ResultMenu->SetClearTime(GM->GetElapsedTime());
		}
	}
	ResultMenu->AddToViewport(100);
	
	FInputModeUIOnly Mode;
	Mode.SetWidgetToFocus(ResultMenu->TakeWidget());
	SetInputMode(Mode);
	bShowMouseCursor = true;
	
	ResultMenu->FocusDefaultButton();			// パッド用フォーカス
}
