// Copyright Uncle Kirill.
#include "UKCharacterStats.h"
#include "UKProgressionFormulas.h"
#include "UKSaveGame.h"
#include "UKGameEventsSubsystem.h"
#include "Engine/GameInstance.h"

FUKCombatStats UUKCharacterStats::GetCombat() const
{
	return UUKProgressionFormulas::GetCombatStats(STR, VIT, AGI, INT, PER, Level);
}

UUKGameEventsSubsystem* UUKCharacterStats::Events() const
{
	// Outer = UUKGameInstance (создаётся в GetOrCreateCharacterStats).
	if (const UGameInstance* GI = Cast<UGameInstance>(GetOuter()))
	{
		return GI->GetSubsystem<UUKGameEventsSubsystem>();
	}
	return UUKGameEventsSubsystem::Get(this);
}

void UUKCharacterStats::ResetForNewGame()
{
	STR = VIT = AGI = INT = PER = 10;
	Level = 1;
	Experience = 0;
	FreeStatPoints = 0;
	Rank = EUKRank::E;
	RecalculateDerived(false);
	CurrentHP = MaxHP;
	CurrentMP = MaxMP;
	ExperienceToNextLevel = UUKProgressionFormulas::ExpToNextLevel(Level);
}

void UUKCharacterStats::RecalculateDerived(bool bPreserveRatio)
{
	if (bPreserveRatio)
	{
		UUKProgressionFormulas::RecalcVitals(MaxHP, MaxMP, CurrentHP, CurrentMP, VIT, INT, Level);
	}
	else
	{
		MaxHP = FMath::RoundToInt(100.f + VIT * 12.f + Level * 8.f);
		MaxMP = FMath::RoundToInt(40.f + INT * 10.f + Level * 4.f);
		CurrentHP = FMath::Min(CurrentHP, MaxHP);
		CurrentMP = FMath::Min(CurrentMP, MaxMP);
	}
	ExperienceToNextLevel = UUKProgressionFormulas::ExpToNextLevel(Level);
}

void UUKCharacterStats::AddExperience(int32 Amount)
{
	if (Amount <= 0) return;

	Experience += Amount;
	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseNotification(TEXT("EXP"), FString::Printf(TEXT("+%d"), Amount));
	}

	while (Experience >= ExperienceToNextLevel)
	{
		Experience -= ExperienceToNextLevel;
		LevelUp();
	}

	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseStatsChanged(this);
	}
}

void UUKCharacterStats::LevelUp()
{
	Level++;
	ExperienceToNextLevel = UUKProgressionFormulas::ExpToNextLevel(Level);
	FreeStatPoints += UUKProgressionFormulas::PointsOnLevelUp(Level);
	RecalculateDerived(false);
	CurrentHP = MaxHP;
	CurrentMP = MaxMP;

	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseLevelUp(Level);
		E->RaiseNotification(TEXT("LEVEL UP"), FString::Printf(TEXT("Уровень %d"), Level));
		E->RaiseHealthChanged(CurrentHP, MaxHP);
		E->RaiseManaChanged(CurrentMP, MaxMP);
	}
}

void UUKCharacterStats::IncreaseStat(EUKStatName Stat)
{
	if (FreeStatPoints <= 0) return;

	const int32 OldMaxHp = MaxHP;
	switch (Stat)
	{
	case EUKStatName::STR: STR++; break;
	case EUKStatName::VIT: VIT++; break;
	case EUKStatName::AGI: AGI++; break;
	case EUKStatName::INT: INT++; break;
	case EUKStatName::PER: PER++; break;
	default: return;
	}
	FreeStatPoints--;
	RecalculateDerived(true);

	if (Stat == EUKStatName::VIT)
	{
		CurrentHP = FMath::Min(MaxHP, CurrentHP + (MaxHP - OldMaxHp));
	}
	if (Stat == EUKStatName::INT)
	{
		CurrentMP = FMath::Min(MaxMP, CurrentMP + 5);
	}

	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseStatsChanged(this);
		E->RaiseHealthChanged(CurrentHP, MaxHP);
		E->RaiseManaChanged(CurrentMP, MaxMP);
	}
}

void UUKCharacterStats::TakeDamage(int32 RawDamage)
{
	int32 Dmg = UUKProgressionFormulas::ApplyIncoming(RawDamage, GetCombat());
	if (IncomingDamageModifier)
	{
		Dmg = IncomingDamageModifier(Dmg);
	}
	if (Dmg <= 0) return;

	CurrentHP = FMath::Max(0, CurrentHP - Dmg);
	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseHealthChanged(CurrentHP, MaxHP);
		if (CurrentHP <= 0)
		{
			E->RaisePlayerDied();
		}
	}
}

void UUKCharacterStats::TakeDamageRaw(int32 Amount)
{
	int32 Dmg = Amount;
	if (IncomingDamageModifier)
	{
		Dmg = IncomingDamageModifier(Dmg);
	}
	if (Dmg <= 0) return;

	CurrentHP = FMath::Max(0, CurrentHP - Dmg);
	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseHealthChanged(CurrentHP, MaxHP);
		if (CurrentHP <= 0)
		{
			E->RaisePlayerDied();
		}
	}
}

void UUKCharacterStats::Heal(int32 Amount)
{
	CurrentHP = FMath::Min(MaxHP, CurrentHP + Amount);
	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseHealthChanged(CurrentHP, MaxHP);
	}
}

void UUKCharacterStats::SetRank(EUKRank NewRank)
{
	Rank = NewRank;
	FreeStatPoints += UUKProgressionFormulas::PointsOnRankUp(NewRank);
	if (UUKGameEventsSubsystem* E = Events())
	{
		E->RaiseRankChanged(NewRank);
		E->RaiseStatsChanged(this);
	}
}

UUKSaveGame* UUKCharacterStats::ToSave(
	const TArray<int32>& OwnedWeapons,
	int32 EquippedWeapon,
	int32 Money) const
{
	UUKSaveGame* Data = NewObject<UUKSaveGame>();
	Data->Level = Level;
	Data->Experience = Experience;
	Data->FreeStatPoints = FreeStatPoints;
	Data->STR = STR;
	Data->VIT = VIT;
	Data->AGI = AGI;
	Data->INT = INT;
	Data->PER = PER;
	Data->CurrentHP = CurrentHP;
	Data->CurrentMP = CurrentMP;
	Data->Rank = Rank;
	Data->OwnedWeapons = OwnedWeapons;
	Data->EquippedWeapon = EquippedWeapon;
	Data->Money = Money;
	return Data;
}

void UUKCharacterStats::FromSave(const UUKSaveGame* Data)
{
	if (!Data) return;

	Level = Data->Level;
	Experience = Data->Experience;
	FreeStatPoints = Data->FreeStatPoints;
	STR = Data->STR;
	VIT = Data->VIT;
	AGI = Data->AGI;
	INT = Data->INT;
	PER = Data->PER;
	Rank = Data->Rank;

	RecalculateDerived(false);
	CurrentHP = Data->CurrentHP;
	CurrentMP = Data->CurrentMP;
	ExperienceToNextLevel = UUKProgressionFormulas::ExpToNextLevel(Level);
}
