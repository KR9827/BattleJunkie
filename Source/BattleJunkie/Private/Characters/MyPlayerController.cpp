#include "Characters/MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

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
