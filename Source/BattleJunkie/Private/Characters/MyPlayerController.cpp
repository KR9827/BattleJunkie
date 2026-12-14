#include "Characters/MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Characters/BaseCharacter.h"
#include "Characters/EnemyBossCharacter.h"
#include "Characters/PlayerCharacter.h"
#include "Components/PlayerCombatComponent.h"
#include "Frameworks/BattleGameMode.h"
#include "Frameworks/BattleMenuWidget.h"
#include "Frameworks/GameHUDWidget.h"
#include "Kismet/GameplayStatics.h"

AMyPlayerController::AMyPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMyPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (PlayerCombatComponent && PlayerCombatComponent->IsLockedOn())
	{
		UpdateLockOnWidgetPosition();
	}
}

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
			HUDWidget->AddToViewport(10);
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
	
	// デリゲートに登録
	APlayerCharacter* PlayerChar = Cast<APlayerCharacter>(InPawn);
	if (PlayerChar)
	{
		PlayerCombatComponent = Cast<UPlayerCombatComponent>(PlayerChar->GetCombatComponent());
		if (PlayerCombatComponent)
		{
			PlayerCombatComponent->OnLockOnChanged.AddUObject(this, &AMyPlayerController::HandleLockOnChanged);
		}
	}
	
	// ロックオンWidgetの生成
	if (!LockOnWidget && LockOnWidgetClass)
	{
		LockOnWidget = CreateWidget<UUserWidget>(this, LockOnWidgetClass);
		
		if (LockOnWidget)
		{
			LockOnWidget->AddToViewport(9);
			LockOnWidget->SetAlignmentInViewport(FVector2D(0.5f, 0.5f));		// Alignmentを中心にする
			LockOnWidget->SetVisibility(ESlateVisibility::Collapsed);				// 非表示
		}
	}
}

void AMyPlayerController::HandleBattleStarted()
{
	// プレイヤー情報をセット
	if (HUDWidget)
	{
		if (ABaseCharacter* PlayerChar = Cast<ABaseCharacter>(CachedPawn.Get()))
		{			
			HUDWidget->SetPlayerCharacter(PlayerChar);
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

void AMyPlayerController::HandleLockOnChanged(bool bIsLockedOn)
{
	if (!LockOnWidget) return;
	
	LockOnWidget->SetVisibility(bIsLockedOn ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void AMyPlayerController::UpdateLockOnWidgetPosition()
{
	if (!PlayerCombatComponent || !LockOnWidget) return;
	
	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(PlayerCombatComponent->GetLockOnTarget());
	if (!Enemy)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("PlayerCombatComponentからロックオンターゲットのポインタを取得できてない"));
		return;
	}
	
	// 表示位置のワールド座標を取得
	USkeletalMeshComponent* Mesh = Enemy->GetMesh();
	if (!Mesh)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("ターゲットのmeshを取得できてない"));
		return;
	}	
	FVector WorldLocation = Mesh->GetSocketLocation(TEXT("LockOnSocket"));
	GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Green, FString::Printf(TEXT("LockOnSocketの座標(x, y, z)：(%0.1f, %0.1f, %0.1f)"), WorldLocation.X, WorldLocation.Y, WorldLocation.Z));
	
	// 表示するスクリーン座標
	FVector2D ScreenPosition;
	
	// ワールド座標からスクリーン座標に変換
	UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
		this,
		WorldLocation,
		ScreenPosition,
		false
	);
	
	GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Green, FString::Printf(TEXT("ロックオンの座標(x, y)：(%0.1f, %0.1f)"), ScreenPosition.X, ScreenPosition.Y));
	
	// 表示位置を渡す
	LockOnWidget->SetPositionInViewport(ScreenPosition, false);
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
