// Copyright Uncle Kirill.
// Порт Progression/ProgressionFormulas.cs — точные формулы (FMath вместо Mathf).
#include "UKProgressionFormulas.h"

int32 UUKProgressionFormulas::ExpToNextLevel(int32 Level)
{
	return FMath::FloorToInt(100.f * FMath::Pow(1.28f, static_cast<float>(Level - 1)));
}

int32 UUKProgressionFormulas::ExpForEnemy(EUKEnemyType Type)
{
	switch (Type)
	{
	case EUKEnemyType::Elite: return 60;
	case EUKEnemyType::Boss:  return 150;
	default:                  return 28;
	}
}

int32 UUKProgressionFormulas::PointsOnLevelUp(int32 NewLevel)
{
	return 2 + ((NewLevel % 5 == 0) ? 1 : 0);
}

int32 UUKProgressionFormulas::PointsOnRankUp(EUKRank Rank)
{
	switch (Rank)
	{
	case EUKRank::D: return 2;
	case EUKRank::C: return 2;
	case EUKRank::B: return 3;
	case EUKRank::A: return 3;
	case EUKRank::S: return 5;
	default:         return 0; // E
	}
}

FUKCombatStats UUKProgressionFormulas::GetCombatStats(int32 STR, int32 VIT, int32 AGI, int32 INT, int32 PER, int32 Level)
{
	FUKCombatStats CS;
	CS.AttackDamage    = FMath::RoundToInt(16.f + STR * 3.5f + Level * 2.2f);
	CS.AttackRange     = 3.2f + PER * 0.04f;
	CS.AttackCooldown  = FMath::Max(0.22f, 0.42f - AGI * 0.008f);
	CS.MoveSpeed       = 3.15f + AGI * 0.06f;
	CS.RunMult         = 1.95f + AGI * 0.008f;
	CS.DamageTakenMult = FMath::Max(0.55f, 1.f - VIT * 0.012f);
	CS.HealAmount      = FMath::RoundToInt(35.f + INT * 5.f + Level * 2.f);
	CS.HealCost        = 20;
	CS.SkillDamage     = FMath::RoundToInt(40.f + INT * 7.f + Level * 3.f);
	CS.SkillCost       = 30;
	CS.SkillRadius     = 6.f + INT * 0.08f;
	CS.CritChance      = FMath::Min(0.35f, 0.05f + PER * 0.012f);
	CS.CritMult        = 1.75f;
	CS.Knockback       = 0.9f + STR * 0.04f;
	return CS;
}

int32 UUKProgressionFormulas::RollAttack(const FUKCombatStats& Stats, bool& OutCrit, float ExtraCritChance)
{
	int32 Dmg = Stats.AttackDamage;
	const float Chance = FMath::Clamp(Stats.CritChance + FMath::Max(0.f, ExtraCritChance), 0.f, 1.f);
	OutCrit = FMath::FRand() < Chance;
	if (OutCrit)
	{
		Dmg = FMath::RoundToInt(Dmg * Stats.CritMult);
	}
	return Dmg;
}

int32 UUKProgressionFormulas::ApplyIncoming(int32 Raw, const FUKCombatStats& Stats)
{
	return FMath::Max(1, FMath::RoundToInt(Raw * Stats.DamageTakenMult));
}

void UUKProgressionFormulas::RecalcVitals(int32& MaxHP, int32& MaxMP, int32& HP, int32& MP, int32 VIT, int32 INT, int32 Level)
{
	const float HpRatio = MaxHP > 0 ? static_cast<float>(HP) / MaxHP : 1.f;
	const float MpRatio = MaxMP > 0 ? static_cast<float>(MP) / MaxMP : 1.f;
	MaxHP = FMath::RoundToInt(100.f + VIT * 12.f + Level * 8.f);
	MaxMP = FMath::RoundToInt(40.f + INT * 10.f + Level * 4.f);
	HP = FMath::Min(MaxHP, FMath::Max(1, FMath::RoundToInt(MaxHP * HpRatio)));
	MP = FMath::Min(MaxMP, FMath::RoundToInt(MaxMP * MpRatio));
}
