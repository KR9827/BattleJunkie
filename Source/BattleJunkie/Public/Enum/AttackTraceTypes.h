// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttackTraceTypes.generated.h"

UENUM(BlueprintType)
enum class ETraceShape : uint8
{
	Sphere,			// 球体
	Box,			// 箱
	Capsule,		// 楕円
};

UENUM(BlueprintType)
enum class ETraceType : uint8
{
	Sweep,			// ソケットを追跡して判定する
	Impact,			// 指定した瞬間の範囲を判定する
};

USTRUCT(BlueprintType)
struct FAttackTraceData									// 攻撃判定のトレースの種類
{
	GENERATED_BODY()
	
	// 攻撃の当たり判定を、ソケット追跡か瞬間の判定か
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	ETraceType TraceType = ETraceType::Sweep;
	
	// 当たり判定の形
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	ETraceShape Shape = ETraceShape::Sphere;
	
	// 当たり判定のソケット名
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	FName AttackSocketName_1 = FName("AttackSocket");
	
	// 当たり判定のソケット名（2つ目が必要な場合に使う）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	FName AttackSocketName_2 = FName("AttackSocket");
	
	// 当たり判定のサイズ（sphere：Xを半径に使用、box：XYZを各軸の半分のサイズとして使用、capsule：Xを半径・Yを半分の長さとして使用）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	FVector ShapeSize = FVector(20.0f, 20.0f, 20.0f);
	
	// ソケットからの位置オフセット（微調整用）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	FVector RelativeOffset = FVector::ZeroVector;
};