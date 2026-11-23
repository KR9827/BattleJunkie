// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/BattleGameMode.h"

#include "Characters/BaseCharacter.h"
#include "Characters/EnemyBossAIController.h"
#include "Characters/EnemyBossCharacter.h"
#include "Kismet/GameplayStatics.h"

ABattleGameMode::ABattleGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	
}

void ABattleGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	// HUDの準備（PlayerControllerのOnPossessのために少し遅らせる）
	GetWorldTimerManager().SetTimer(
		StartDelayHandle,
		this,
		&ABattleGameMode::StartSequence,
		0.5f,
		false
	);
}

void ABattleGameMode::StartSequence()
{
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("StartSequenceが呼ばれた"));
	
	// フェーズをカウントダウンに変更
	SetPhase(EBattlePhase::Countdown);
	// ボスをスポーンする
	SpawnBoss();
	
	PlayerChar = Cast<ABaseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!PlayerChar.IsValid())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("PlayerChar問題あり"));
		return;
	}
	
	// デリゲートを登録
	PlayerChar->OnDeath.AddDynamic(this, &ABattleGameMode::OnPlayerDefeated);
		
	// プレイヤーの操作を受け付けない
	APlayerController* PC = Cast<APlayerController>(PlayerChar->GetController());
	PlayerChar->DisableInput(PC);
	
	// カウントダウンの値をセット
	CountdownValue = CountdownStart;
	// 通知
	OnCountdownChanged.Broadcast(CountdownValue);
	// タイマーをセット
	GetWorldTimerManager().SetTimer(
		CountdownHandle,
		this,
		&ABattleGameMode::CountdownTick,
		1.0f,
		true								// 1秒ごとに関数を呼ぶことでカウントダウンしていく
	);
}

void ABattleGameMode::CountdownTick()
{
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, TEXT("CountdownTickが呼ばれた"));
	
	// カウントを減らす
	--CountdownValue;
	// カウントの数値が変わったことを通知する
	OnCountdownChanged.Broadcast(CountdownValue);
	
	// カウントが終わったらタイマーを消す
	if (CountdownValue <= 0)
	{
		GetWorldTimerManager().ClearTimer(CountdownHandle);
		// 戦闘開始の処理
		BeginBattle();
	}
}

void ABattleGameMode::BeginBattle()
{
	// 戦闘の時間をリセット
	ElapsedTime = 0.0f;
	// フェーズを戦闘中に変更
	SetPhase(EBattlePhase::Playing);
	
	// プレイヤーの操作を受け付ける
	if (PlayerChar.IsValid())
	{
		APlayerController* PC = Cast<APlayerController>(PlayerChar->GetController());
		if (PC)
		{
			PlayerChar->EnableInput(PC);
		}
	}
	
	// ボスのAIを動かす
	if (Boss.IsValid())
	{
		if (AEnemyBossAIController* BossAI = Cast<AEnemyBossAIController>(Boss->GetController()))
		{
			BossAI->StartBattleLogic();
		}
	}
}

void ABattleGameMode::SetPhase(EBattlePhase NewPhase)
{
	BattlePhase = NewPhase;
	OnBattlePhaseChanged.Broadcast(NewPhase);
}

void ABattleGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 時間をカウントしていく
	if (BattlePhase == EBattlePhase::Playing)
	{
		ElapsedTime += DeltaTime;
	}
}

void ABattleGameMode::SpawnBoss()
{
	if (!BossClass) return;
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("SpawnBossが呼ばれた"));
	
	TArray<AActor*> Points;
	UGameplayStatics::GetAllActorsWithTag(this, BossSpawnTag, Points);
	if (Points.Num() == 0) return;
	
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	AEnemyBossCharacter* Spawned = GetWorld()->SpawnActor<AEnemyBossCharacter>(
		BossClass,
		Points[0]->GetActorTransform(),
		Params
	);
	if (!Spawned) return;
	
	Boss = Spawned;
	Boss->OnDeath.AddDynamic(this, &ABattleGameMode::OnBossDefeated);
	Boss->OnBossRemoved.AddUObject(this, &ABattleGameMode::OnBossRemoved);
	
	// 登場演出などを書く
}

FText ABattleGameMode::FormatTime(float Seconds)
{
	const int32 Total = FMath::FloorToInt(Seconds);							// 小数点以下切り捨て
	const int32 Min = Total / 60;											// 60で割って「分」を出す
	const int32 Sec = Total % 60;											// 60で割った余りで「秒」を出す
	const int32 Centi = FMath::FloorToInt((Seconds - Total) * 100.0f);	// 少数部分を取り出して、100倍して整数として取得
	
	return FText::FromString(FString::Printf(TEXT("%02d:%02d.%02d"), Min, Sec, Centi));
}

void ABattleGameMode::OnBossDefeated()
{
	
	// リザルト表示とかを呼ぶ
}

void ABattleGameMode::OnBossRemoved()
{
	
}

void ABattleGameMode::OnPlayerDefeated()
{
	
}

void ABattleGameMode::NotifyResult(bool bCleared)
{
	
}
