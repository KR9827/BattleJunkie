// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BattleGameMode.generated.h"

class ABaseCharacter;
class AEnemyBossCharacter;

// 戦闘の進行状態
UENUM(BlueprintType)
enum class EBattlePhase : uint8
{
	Waiting,			// 戦闘開始前
	Countdown,			// カウントダウン中
	Playing,			// 戦闘中
	Cleared,			// 勝利
	Failed,				// 敗北
};

// デリゲートの設定
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCountdownChanged, int32, Count);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBattlePhaseChanged, EBattlePhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnResultRequested, bool, bCleared);
DECLARE_MULTICAST_DELEGATE(FOnBattleStarted);

/**
 * 
 */
UCLASS()
class BATTLEJUNKIE_API ABattleGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	ABattleGameMode();
	
	static FText FormatTime(float Seconds);
	
	// リトライ時の処理
	void RetryBattle();
	
	// タイトルに戻る時の処理
	void ReturnToTitle();
	
	// ゲッター関数
	float GetElapsedTime() const { return ElapsedTime; }
	EBattlePhase GetBattlePhase() const { return BattlePhase; }
	
	// カウントダウンの数値が変更された時に通知するデリゲート
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FOnCountdownChanged OnCountdownChanged;
	// バトルフェーズが変更去れたときに通知するデリゲート
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FOnBattlePhaseChanged OnBattlePhaseChanged;
	// 戦闘結果のデリゲート
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FOnResultRequested OnResultRequested;
	// 戦闘開始時のデリゲート
	FOnBattleStarted OnBattleStarted;
	
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	// レベルに入ってカウントダウンを始めるための処理
	void StartSequence();
	
	// カウントダウンをカウントする
	void CountdownTick();
	
	// 戦闘開始時の処理
	void BeginBattle();
	
	// フェーズをセットする
	void SetPhase(EBattlePhase NewPhase);
	
	// ボスをスポーンさせる
	void SpawnBoss();
	
	// 戦闘結果の処理
	void NotifyResult(bool bCleared);
	
	// ボスを倒した時に呼ぶ関数
	UFUNCTION()
	void OnBossDefeated();
	
	// プレイヤーが倒された時に呼ぶ関数
	UFUNCTION()
	void OnPlayerDefeated();
	
	// ボスが消えた時の処理
	void OnBossRemoved();
	
	// BGMを再生する処理
	void PlayBGM(USoundBase* BGM);
	// BGMを止める処理
	void StopBGM();
	
	// ボスキャラのクラス
	UPROPERTY(EditAnywhere, Category = "Battle|Class")
	TSubclassOf<AEnemyBossCharacter> BossClass;
	
	// ボスのスポーンのタグ名
	UPROPERTY(EditAnywhere, Category = "Battle|Name")
	FName BossSpawnTag = TEXT("BossSpawn");
	
	// 何秒からカウントダウンするか
	UPROPERTY(EditAnywhere, Category = "Battle|Countdown")
	int32 CountdownStart = 3;
	
	// プレイヤーの死亡AMが終わってからメニュー出すまでの時間
	UPROPERTY(EditAnywhere, Category = "Battle|Delay")
	float FailedMenuDelay = 1.0f;
	
	// タイトルのレベルの名前
	UPROPERTY(EditAnywhere, Category = "Battle|Name")
	FName TitleLevelName = TEXT("Title");
	
	// フェーズの状態
	EBattlePhase BattlePhase = EBattlePhase::Waiting;
	
	// 経過した時間
	float ElapsedTime = 0.0f;
	
	// 今のカウントダウンの数値
	int32 CountdownValue = 0;
	
	// タイマーハンドル
	FTimerHandle StartDelayHandle;
	FTimerHandle CountdownHandle;
	FTimerHandle FailedMenuHandle;
	
	// キャラの弱ポインタ
	TWeakObjectPtr<ABaseCharacter> PlayerChar;
	TWeakObjectPtr<AEnemyBossCharacter> Boss;
	
	/* BGM */
	// 戦闘BGM
	UPROPERTY(EditAnywhere, Category = "Sounds|BGM")
	TObjectPtr<USoundBase> BattleBGM;
	// 勝利BGM
	UPROPERTY(EditAnywhere, Category = "Sounds|BGM")
	TObjectPtr<USoundBase> WinBGM;
	// 敗北BGM
	UPROPERTY(EditAnywhere, Category = "Sounds|BGM")
	TObjectPtr<USoundBase> LoseBGM;
	// 今再生中のBGMを保持
	UPROPERTY()
	TObjectPtr<UAudioComponent> CurrentBGM;
};
