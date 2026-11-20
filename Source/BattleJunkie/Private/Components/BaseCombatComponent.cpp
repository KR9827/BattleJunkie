#include "Components/BaseCombatComponent.h"
#include "Engine/StaticMeshSocket.h"
#include "GameFramework/Character.h"
#include "Interfaces/DamageableInterface.h"
#include "Enum/AttackTraceTypes.h"
#include "Enum/PlayerTypes.h"

UBaseCombatComponent::UBaseCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UBaseCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	OwnerChar = Cast<ACharacter>(GetOwner());
	
	//RightWeaponMesh = OwnerChar->GetComponentByClass()
}


void UBaseCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

ERelativeDirection UBaseCombatComponent::CalculateDirectionToTarget(AActor* TargetActor)
{
	// ターゲットが存在しない場合はデフォルトで正面を返す
	if (!TargetActor) return ERelativeDirection::Front;

	AActor* MyOwner = GetOwner();
	if (!MyOwner) return ERelativeDirection::Front;

	// 自分からターゲットへの方向ベクトル
	FVector DirToTarget = (TargetActor->GetActorLocation() - MyOwner->GetActorLocation()).GetSafeNormal2D();

	// 各方向との「一致度」を内積（Dot Product）で計算
	// 1.0に近いほどその方向を向いており、-1.0に近いほど逆方向、0なら直角
	float ForwardDot  = FVector::DotProduct(MyOwner->GetActorForwardVector(), DirToTarget);
	float BackwardDot = FVector::DotProduct(-MyOwner->GetActorForwardVector(), DirToTarget);
	float RightDot    = FVector::DotProduct(MyOwner->GetActorRightVector(), DirToTarget);
	float LeftDot     = FVector::DotProduct(-MyOwner->GetActorRightVector(), DirToTarget);

	// 前方をデフォルトの最大値として初期化
	float MaxDot = ForwardDot;
	ERelativeDirection Result = ERelativeDirection::Front;

	// 前・後・左・右の中で、最も内積値が大きい（ターゲットの方向に最も近い）方向を特定する
	if (BackwardDot > MaxDot) { MaxDot = BackwardDot; Result = ERelativeDirection::Back; }
	if (RightDot > MaxDot)    { MaxDot = RightDot;    Result = ERelativeDirection::Right; }
	if (LeftDot > MaxDot)     { MaxDot = LeftDot;     Result = ERelativeDirection::Left; }

	return Result;
}

void UBaseCombatComponent::StartAttackTrace()
{		
	// 一旦プレイヤーと敵それぞれで処理を書く
	// 余裕がでてリファクタリングする時などに、共通か出来る場所をここに移行してくる
	
	//CurrentAttackSocket = CurrentAttackInfo.AttackTrace.StartSocketName;
	//
	//// メッシュとソケットが有効かチェックして初期位置を記憶
	//if (OwnerChar->GetMesh() && !CurrentAttackSocket.IsNone())
	//{
	//	PrevLocation = OwnerChar->GetMesh()->GetSocketLocation(CurrentAttackSocket);
	//}
	//else
	//{
	//	// 無い場合の保険で、プレイヤーのルート座標
	//	PrevLocation = OwnerChar->GetActorLocation();
	//}
	//
	//// リストをクリア
	//AlreadyHitActors.Empty();
}

void UBaseCombatComponent::TickAttackTrace()
{
	// 一旦プレイヤーと敵それぞれで処理を書く
	// 余裕がでてリファクタリングする時などに、共通か出来る場所をここに移行してくる
	
	//if (!OwnerChar || !OwnerChar->GetMesh()) return;
	//if (CurrentAttackSocket.IsNone()) return;
	//
	//USkeletalMeshComponent* Mesh = OwnerChar->GetMesh();
	//
	//// ソケットの今のワールド座標を取得
	//CurrentLocation = Mesh->GetSocketLocation(CurrentAttackSocket);
	//
	//// データに応じてトレースの形を切り替え
	//FCollisionShape CollisionShape;
	//switch (CurrentAttackInfo.AttackTrace.Shape)
	//{
	//case ETraceShape::Sphere:
	//	CollisionShape = FCollisionShape::MakeSphere(CurrentAttackInfo.AttackTrace.ShapeSize.X);
	//	break;
	//	
	//case ETraceShape::Box:
	//	CollisionShape = FCollisionShape::MakeBox(CurrentAttackInfo.AttackTrace.ShapeSize);
	//	break;
	//	
	//case ETraceShape::Capsule:
	//	CollisionShape = FCollisionShape::MakeCapsule(CurrentAttackInfo.AttackTrace.ShapeSize.X, CurrentAttackInfo.AttackTrace.ShapeSize.Y);
	//	break;
	//}
	//
	//// トレースの実行
	//TArray<FHitResult> HitResults;
	//FCollisionQueryParams QueryParams;
	//QueryParams.AddIgnoredActor(OwnerChar);			// 自分を除外する
	//
	//bool bHit = GetWorld()->SweepMultiByChannel(
	//	HitResults,
	//	PrevLocation,
	//	CurrentLocation,
	//	FQuat::Identity,
	//	ECC_Pawn,
	//	CollisionShape,
	//	QueryParams
	//);
	//
	//// 当たり判定をデバッグ表示
	//switch (CurrentAttackInfo.AttackTrace.Shape)
	//{
	//case ETraceShape::Sphere:
	//	DrawDebugSphere(GetWorld(), CurrentLocation, 
	//		CurrentAttackInfo.AttackTrace.ShapeSize.X, 16, 
	//		FColor::Yellow, false, 0.0f, 0, 1.0f);
	//	break;
	//case ETraceShape::Box:
	//	DrawDebugBox(GetWorld(), CurrentLocation, 
	//		CurrentAttackInfo.AttackTrace.ShapeSize, FColor::Yellow, 
	//		false, 0.0f, 0, 1.0f);
	//	break;
	//case ETraceShape::Capsule:
	//	DrawDebugCapsule(GetWorld(), CurrentLocation, 
	//		CurrentAttackInfo.AttackTrace.ShapeSize.X, CurrentAttackInfo.AttackTrace.ShapeSize.Y, 
	//		FQuat::Identity, FColor::Yellow, false, 0.0f, 0, 1.0f);
	//	break;
	//}
	//	
	//// ヒットした敵への処理
	//if (bHit)
	//{
	//	for (const FHitResult& Hit : HitResults)
	//	{
	//		AActor* HitActor = Hit.GetActor();
	//		// 有効なアクター、かつまだ攻撃が当たってない敵の場合
	//		if (HitActor && !AlreadyHitActors.Contains(HitActor))
	//		{
	//			// 重複防止、リストに追加
	//			AlreadyHitActors.Add(HitActor);
	//			
	//			if (HitActor->Implements<UDamageableInterface>())
	//			{
	//				IDamageableInterface::Execute_ApplyDamage(HitActor, CurrentAttackInfo.Damage, OwnerChar, CurrentAttackInfo.HitReaction);
	//			}
	//		}
	//	}
	//}
	//// 今のフレームの位置を1フレーム前の位置に保存
	//PrevLocation = CurrentLocation;
}

void UBaseCombatComponent::EndAttackTrace()
{
	// リストを空にする
	AlreadyHitActors.Empty();
	CurrentAttackSocket = NAME_None;
}

void UBaseCombatComponent::HandleTakeDamage(float Damage, float StunValue, AActor* DamageCauser, EHitReactionType HitReactionType)
{
	
}
