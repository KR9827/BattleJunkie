// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/EnemyBossCombatComponent.h"
#include "Characters/EnemyBossAIController.h"
#include "Characters/EnemyBossCharacter.h"
#include "Components/EnemyGolemCombatComponent.h"
#include "Kismet/GameplayStatics.h"


UEnemyBossCombatComponent::UEnemyBossCombatComponent()
{
	
}

void UEnemyBossCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	EnemyBossChar = Cast<AEnemyBossCharacter>(OwnerChar);
	if (!EnemyBossChar) return;
	
	BossAIController = Cast<AEnemyBossAIController>(EnemyBossChar->GetController());
	if (!BossAIController) return;
}

void UEnemyBossCombatComponent::HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType)
{
	if (!EnemyBossChar || EnemyBossChar->IsDead()) return;
	
	// スタン値を取得して加算
	EnemyBossChar->AddStunValue(StunValue);
}

bool UEnemyBossCombatComponent::ExecuteAttack()
{
	if (!EnemyBossChar) return false;
	
	if (EnemyBossChar->GetBossState() == EBossEnemyState::Attack)
	{
		ExecuteNormalAttack();
	}
	else if (EnemyBossChar->GetBossState() == EBossEnemyState::SkillAttack)
	{
		ExecuteSkillAttack();
	}
	else if (EnemyBossChar->GetBossState() == EBossEnemyState::SpecialAttack)
	{
		ExecuteSpecialAttack();
	}
	
	return true;
}

void UEnemyBossCombatComponent::ExecuteNormalAttack()
{
	
}
void UEnemyBossCombatComponent::ExecuteSkillAttack()
{
	
}
void UEnemyBossCombatComponent::ExecuteSpecialAttack()
{
	
}

void UEnemyBossCombatComponent::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("スペシャル攻撃は中断！"));
	}
	
	OnAttackSequenceFinished.Broadcast(bInterrupted);
}

void UEnemyBossCombatComponent::StartAttackTrace()
{
	if (!SkeletalMesh)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("SkeletalMeshがnullptrになってる！"));
		return;
	}
	
	// 今回の攻撃で使われるソケットを取得
	CurrentAttackSocket = CurrentAttackInfo.AttackTrace.AttackSocketName_1;
	// ソケットの位置を取得
	PrevLocation = SkeletalMesh->GetSocketLocation(CurrentAttackSocket);
	
	// リストをクリア
	AlreadyHitActors.Empty();
}

void UEnemyBossCombatComponent::TickAttackTrace()
{
	if (!SkeletalMesh) return;
	
	// ソケットの今の位置を取得
	CurrentLocation = SkeletalMesh->GetSocketLocation(CurrentAttackSocket);
	
	// データに応じてトレースの形を切り替え
	FCollisionShape CollisionShape;
	switch (CurrentAttackInfo.AttackTrace.Shape)
	{
	case ETraceShape::Sphere:
		CollisionShape = FCollisionShape::MakeSphere(CurrentAttackInfo.AttackTrace.ShapeSize.X);
		break;
		
	case ETraceShape::Box:
		CollisionShape = FCollisionShape::MakeBox(CurrentAttackInfo.AttackTrace.ShapeSize);
		break;
		
	case ETraceShape::Capsule:
		CollisionShape = FCollisionShape::MakeCapsule(CurrentAttackInfo.AttackTrace.ShapeSize.X, CurrentAttackInfo.AttackTrace.ShapeSize.Y);
		break;
	}
	
	// トレースの実行
	TArray<FHitResult> HitResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(EnemyBossChar);
	
	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		PrevLocation,
		CurrentLocation,
		FQuat::Identity,
		ECC_Pawn,
		CollisionShape,
		QueryParams
	);
	
	// 当たり判定をデバッグ表示
	switch (CurrentAttackInfo.AttackTrace.Shape)
	{
	case ETraceShape::Sphere:
		DrawDebugSphere(GetWorld(), CurrentLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize.X, 16, 
			FColor::Yellow, false, 0.0f, 0, 1.0f);
		break;
	case ETraceShape::Box:
		DrawDebugBox(GetWorld(), CurrentLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize, FColor::Yellow, 
			false, 0.0f, 0, 1.0f);
		break;
	case ETraceShape::Capsule:
		DrawDebugCapsule(GetWorld(), CurrentLocation, 
			CurrentAttackInfo.AttackTrace.ShapeSize.Y, CurrentAttackInfo.AttackTrace.ShapeSize.X, 
			FQuat::Identity, FColor::Yellow, false, 0.0f, 0, 1.0f);
		break;
	}
	
	// ヒットした敵への処理
	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			// 有効なアクター、かつまだ攻撃が当たってない敵の場合
			if (HitActor && !AlreadyHitActors.Contains(HitActor))
			{
				// 重複防止、リストに追加
				AlreadyHitActors.Add(HitActor);
				
				if (HitActor->Implements<UDamageableInterface>())
				{
					IDamageableInterface::Execute_ApplyDamage(HitActor, CurrentAttackInfo.Damage, 0.0f, OwnerChar, CurrentAttackInfo.HitReaction);
				}
				
				// ヒットSE処理
				if (CurrentAttackInfo.HitSound)
				{
					UGameplayStatics::PlaySoundAtLocation(this, CurrentAttackInfo.HitSound, Hit.ImpactPoint);
				}
				
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("ここが読まれてる"));
				
				// カメラシェイクを再生
				//if (CurrentNormalAttackInfo.CameraShake)
				//{
				//	PlayHitCameraShake(CurrentNormalAttackInfo.CameraShake);
				//}
			}
		}
	}
	
	// 今のフレームの位置を1フレーム前の位置に保存
	PrevLocation = CurrentLocation;
}

void UEnemyBossCombatComponent::EndAttackTrace()
{
	Super::EndAttackTrace();
}

bool UEnemyBossCombatComponent::ExecuteStagger()
{
	if (!EnemyBossChar || !HitReactionDataAsset) return false;
	
	UAnimMontage* Montage = nullptr;
	
	if (HitReactionDataAsset->ReactionInfo.StaggerMontage != nullptr)
	{
		Montage = HitReactionDataAsset->ReactionInfo.StaggerMontage;
	}
	
	if (Montage)
	{
		EnemyBossChar->PlayAnimMontage(Montage);
		
		UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
		if (!AnimInstance) return false;
		
		// デリゲートの設定
		FOnMontageEnded EndedDelegate;
		EndedDelegate.BindUObject(this, &UEnemyBossCombatComponent::OnStaggerEnd);
		AnimInstance->Montage_SetEndDelegate(EndedDelegate, Montage);
	}
	
	return true;
}

void UEnemyBossCombatComponent::OnStaggerEnd(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("よろけは中断！"));
	}
	
	OnStaggerFinished.Broadcast(bInterrupted);
}

bool UEnemyBossCombatComponent::ExecuteStun()
{
	if (!EnemyBossChar || !HitReactionDataAsset) return false;
	
	// DAからスタン時間を取得
	const float StunTime = HitReactionDataAsset->ReactionInfo.StunTime;
	if (StunTime <= 0.0f) return false;
	
	UAnimMontage* Montage = nullptr;
	
	if (HitReactionDataAsset->ReactionInfo.StunMontage != nullptr)
	{
		Montage = HitReactionDataAsset->ReactionInfo.StunMontage;
	}
	
	if (Montage)
	{
		EnemyBossChar->PlayAnimMontage(Montage);
	}
	
	// 念のため、以前のタイマーが残ってれば解除
	GetWorld()->GetTimerManager().ClearTimer(StunTimerHandle);
	
	// タイマーの設定
	GetWorld()->GetTimerManager().SetTimer(
		StunTimerHandle,
		this,
		&UEnemyBossCombatComponent::OnStunEnd,
		StunTime,
		false
	);
	
	return true;
}

void UEnemyBossCombatComponent::OnStunEnd()
{
	if (!EnemyBossChar) return;
	// アニメーションを止める
	EnemyBossChar->StopAnimMontage();
	
	// スタン終了を通知する
	OnStunFinished.Broadcast();
}

void UEnemyBossCombatComponent::CancelStun()
{
	// タイマーをクリアする
	GetWorld()->GetTimerManager().ClearTimer(StunTimerHandle);
}

bool UEnemyBossCombatComponent::PlayDeathMontage()
{
	if (!EnemyBossChar || !HitReactionDataAsset) return false;
	
	// 実行中のを止める
	CancelStun();
	//HideAttackIndicator();
	
	// 再生モンタージュ
	UAnimMontage* Montage = HitReactionDataAsset->ReactionInfo.DeathMontage;
	if (!Montage) return false;
	
	UAnimInstance* AnimInstance = EnemyBossChar->GetMesh()->GetAnimInstance();
	if (!AnimInstance) return false;
	
	// AMの再生
	EnemyBossChar->PlayAnimMontage(Montage);
	
	// デリゲートの設定
	FOnMontageEnded EndedDelegate;
	EndedDelegate.BindUObject(this, &UEnemyBossCombatComponent::OnDeathMontageEnded);
	AnimInstance->Montage_SetEndDelegate(EndedDelegate, Montage);
	
	return true;
}

void UEnemyBossCombatComponent::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("死亡AMが中断された！"));
	}
	
	if (!EnemyBossChar) return;
	
	USkeletalMeshComponent* Mesh = EnemyBossChar->GetMesh();
	if (!Mesh) return;
	
	// メッシュをラグドールに切り替える
	Mesh->SetCollisionProfileName(TEXT("Ragdoll"));
	Mesh->SetSimulatePhysics(true);
	Mesh->SetAllBodiesPhysicsBlendWeight(1.0f);				// 物理シミュレーションの比重
	
	GetWorld()->GetTimerManager().SetTimer(
		RagdollTimerHandle,
		this,
		&UEnemyBossCombatComponent::OnRagdollTimeFinished,
		RagdollDuration,
		false
	);
}

void UEnemyBossCombatComponent::OnRagdollTimeFinished()
{
	OnDeathSequenceFinished.Broadcast();
}


