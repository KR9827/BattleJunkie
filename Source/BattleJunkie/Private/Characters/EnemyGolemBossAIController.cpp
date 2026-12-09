// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyGolemBossAIController.h"
#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyGolemBossAIController::AEnemyGolemBossAIController()
{
	
}

void AEnemyGolemBossAIController::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyGolemBossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}

void AEnemyGolemBossAIController::OnUnPossess()
{
	Super::OnUnPossess();
}

void AEnemyGolemBossAIController::DecideAttack()
{	
	if (!EnemyBossChar) return;
	
	const float CurrentHP = EnemyBossChar->GetCurrentHP();
	const float MaxHP = EnemyBossChar->GetMaxHP();
	
	if (!bTriggerHalfHP && MaxHP > 0.0f && CurrentHP <= MaxHP * 0.5f)
	{
		bTriggerHalfHP = true;
		ChangeBossState(EBossEnemyState::SpecialAttack);
		return;
	}
	
	float RandomVal = FMath::FRandRange(0.0f, 1.0f);
	
	if (!bTriggerHalfHP)
	{
		// 70%の確率で通常攻撃
		if (RandomVal >= 0.3f)
		{
			ChangeBossState(EBossEnemyState::Attack);
		}
		// 30％の確率でスキル攻撃
		else
		{
			ChangeBossState(EBossEnemyState::SkillAttack);
		}
		
		return;
	}
	
	// 60%の確率で通常攻撃
	if (RandomVal >= 0.4f)
	{
		ChangeBossState(EBossEnemyState::Attack);
	}
	// 30％の確率でスキル攻撃
	else if (RandomVal >= 0.1f)
	{
		ChangeBossState(EBossEnemyState::SkillAttack);
	}
	// 10％の確率でスペシャル攻撃
	else
	{
		ChangeBossState(EBossEnemyState::SpecialAttack);
	}
}

void AEnemyGolemBossAIController::DecideNextAction()
{
	// プレイヤーとの距離が指定の値より遠かったら移動
	if (DistanceToPlayer >= CombatRange)
	{
		ChangeBossState(EBossEnemyState::Reposition);
		
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("距離遠いから移動..."));
		
		return;
	}
	
	// まだクールタイム中なら移動する
	if (!CanAttack())
	{
		ChangeBossState(EBossEnemyState::Reposition);
		
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("まだクールダウン中..."));
		
		return;
	}
	
	
	// ===== 攻撃可能の時 =====
	float RandomValue = FMath::FRandRange(0.0f, 1.0f);
	if (RandomValue >= 0.2f)
	{
		// 攻撃を選択
		DecideAttack();
		
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("次の行動は攻撃！"));
	}
	else
	{
		// 移動する
		ChangeBossState(EBossEnemyState::Reposition);
		
		// デバログ
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("次の行動は移動"));
	}	
}

void AEnemyGolemBossAIController::ApplyMovementByState(EBossEnemyState State)
{
	AEnemyBossCharacter* Boss = Cast<AEnemyBossCharacter>(GetPawn());
	if (!Boss) return;
	UCharacterMovementComponent* MoveComp = Boss->GetCharacterMovement();
	if (!MoveComp) return;
	
	AActor* TargetActor = GetTargetActor();
	
	switch (State)
	{
	case EBossEnemyState::Dead:
		MoveComp->MaxWalkSpeed = 0.0f;
		MoveComp->DisableMovement();
		ClearFocus(EAIFocusPriority::Gameplay);
		break;
		
	case EBossEnemyState::Stagger:
	case EBossEnemyState::Stun:
		SetMovementFacingDirection(Boss, MoveComp, 0.0f);
		
		break;
		
	case EBossEnemyState::Reposition:	
		SetMovementFacingDirection(Boss, MoveComp, RepositionMoveSpeed);
		
		break;
		
	case EBossEnemyState::Combat:
	case EBossEnemyState::Attack:
	case EBossEnemyState::SkillAttack:
		SetMovementFacingTarget(Boss, MoveComp, AttackMoveSpeed, TargetActor);
		
		break;
		
	case EBossEnemyState::SpecialAttack:
		SetMovementFacingDirection(Boss, MoveComp, AttackMoveSpeed);
		
		break;
		
	default:
		SetMovementFacingDirection(Boss, MoveComp, ChaseMoveSpeed);
		
		break;
	}
}
