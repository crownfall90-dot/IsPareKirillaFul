// Copyright Uncle Kirill.
// Порт базовых типов из Unity: Core/Ranks.cs + Progression/ProgressionFormulas.cs (CombatStats).
#pragma once

#include "CoreMinimal.h"
#include "UKTypes.generated.h"

/** Ранг персонажа (прогрессия силы). */
UENUM(BlueprintType)
enum class EUKRank : uint8
{
	E  UMETA(DisplayName = "E"),
	D  UMETA(DisplayName = "D"),
	C  UMETA(DisplayName = "C"),
	B  UMETA(DisplayName = "B"),
	A  UMETA(DisplayName = "A"),
	S  UMETA(DisplayName = "S")
};

/** Категория врага для опыта. */
UENUM(BlueprintType)
enum class EUKEnemyType : uint8
{
	Normal UMETA(DisplayName = "Normal"),
	Elite  UMETA(DisplayName = "Elite"),
	Boss   UMETA(DisplayName = "Boss")
};

/** Производные боевые характеристики из STR/VIT/AGI/INT/PER + level. */
USTRUCT(BlueprintType)
struct FUKCombatStats
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Combat") int32 AttackDamage = 16;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float AttackRange = 3.2f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float AttackCooldown = 0.42f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float MoveSpeed = 3.15f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float RunMult = 1.95f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float DamageTakenMult = 1.f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") int32 HealAmount = 35;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") int32 HealCost = 20;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") int32 SkillDamage = 40;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") int32 SkillCost = 30;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float SkillRadius = 6.f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float CritChance = 0.05f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float CritMult = 1.75f;
	UPROPERTY(BlueprintReadOnly, Category = "Combat") float Knockback = 0.9f;
};

namespace UKRank
{
	static constexpr int32 Count = 6;

	FORCEINLINE int32 ToIndex(EUKRank Rank) { return static_cast<int32>(Rank); }

	FORCEINLINE FString ToString(EUKRank Rank)
	{
		static const TCHAR* Names[] = { TEXT("E"), TEXT("D"), TEXT("C"), TEXT("B"), TEXT("A"), TEXT("S") };
		const int32 Idx = ToIndex(Rank);
		return (Idx >= 0 && Idx < Count) ? FString(Names[Idx]) : FString(TEXT("E"));
	}

	FORCEINLINE EUKRank FromString(const FString& S)
	{
		if (S == TEXT("D")) return EUKRank::D;
		if (S == TEXT("C")) return EUKRank::C;
		if (S == TEXT("B")) return EUKRank::B;
		if (S == TEXT("A")) return EUKRank::A;
		if (S == TEXT("S")) return EUKRank::S;
		return EUKRank::E;
	}
}
