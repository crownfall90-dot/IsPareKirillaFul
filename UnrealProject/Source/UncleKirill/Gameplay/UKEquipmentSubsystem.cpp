// Copyright Uncle Kirill.
#include "UKEquipmentSubsystem.h"
#include "UKCharacterStats.h"
#include "UKWalletSubsystem.h"
#include "UKGameEventsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

bool UUKEquipmentSubsystem::Owns(EUKWeaponId Id) const
{
	if (Id == EUKWeaponId::None) return false;
	return OwnedWeapons.Contains(static_cast<int32>(Id));
}

TArray<int32> UUKEquipmentSubsystem::CollectOwnedIds() const
{
	return OwnedWeapons;
}

void UUKEquipmentSubsystem::RestoreOwned(const TArray<int32>& OwnedIds, int32 EquippedId)
{
	if (OwnedIds.Num() > 0)
	{
		OwnedWeapons = OwnedIds;
		OwnedWeapons.RemoveAll([](int32 Id) { return Id <= 0; });
	}

	const EUKWeaponId Want = static_cast<EUKWeaponId>(EquippedId);
	if (Want != EUKWeaponId::None && Owns(Want))
	{
		Equip(Want, false, nullptr);
	}
	else
	{
		EquipBestOwned();
	}
}

bool UUKEquipmentSubsystem::FindDef(EUKWeaponId Id, FUKWeaponDef& OutDef) const
{
	if (const FUKWeaponDef* D = UKWeapons::Find(Id))
	{
		OutDef = *D;
		return true;
	}
	return false;
}

bool UUKEquipmentSubsystem::NextUnowned(FUKWeaponDef& OutDef) const
{
	for (const FUKWeaponDef& D : UKWeapons::Catalog())
	{
		if (!Owns(D.Id))
		{
			OutDef = D;
			return true;
		}
	}
	return false;
}

bool UUKEquipmentSubsystem::Purchase(EUKWeaponId Id, UUKCharacterStats* Stats)
{
	const FUKWeaponDef* Def = UKWeapons::Find(Id);
	if (!Def || Owns(Id)) return false;

	UUKWalletSubsystem* Wallet = GetGameInstance() ? GetGameInstance()->GetSubsystem<UUKWalletSubsystem>() : nullptr;
	if (!Wallet || !Wallet->Spend(Def->Price)) return false;

	OwnedWeapons.AddUnique(static_cast<int32>(Id));

	if (Stats)
	{
		Stats->STR += Def->StrBonus;
		Stats->AGI += Def->AgiBonus;
		Stats->RecalculateDerived(true);
		if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(GetGameInstance()))
		{
			E->RaiseStatsChanged(Stats);
		}
	}

	Equip(Id, false, nullptr);
	return true;
}

void UUKEquipmentSubsystem::Equip(EUKWeaponId Id, bool bApplyStatBonuses, UUKCharacterStats* Stats)
{
	Equipped = Id;
	// Визуальный проп (AttachProp) подключится, когда появится ACharacter + скелет.

	if (bApplyStatBonuses && Stats)
	{
		if (const FUKWeaponDef* Def = UKWeapons::Find(Id))
		{
			Stats->STR += Def->StrBonus;
			Stats->AGI += Def->AgiBonus;
			Stats->RecalculateDerived(true);
			if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(GetGameInstance()))
			{
				E->RaiseStatsChanged(Stats);
			}
		}
	}
}

int32 UUKEquipmentSubsystem::ModifyDamage(int32 BaseDamage) const
{
	if (const FUKWeaponDef* Def = UKWeapons::Find(Equipped))
	{
		return BaseDamage + Def->DamageBonus;
	}
	return BaseDamage;
}

float UUKEquipmentSubsystem::ExtraCritChance() const
{
	if (const FUKWeaponDef* Def = UKWeapons::Find(Equipped))
	{
		return Def->CritBonus;
	}
	return 0.f;
}

void UUKEquipmentSubsystem::EquipBestOwned()
{
	EUKWeaponId Best = EUKWeaponId::None;
	for (const FUKWeaponDef& D : UKWeapons::Catalog())
	{
		if (Owns(D.Id) && static_cast<uint8>(D.Id) > static_cast<uint8>(Best))
		{
			Best = D.Id;
		}
	}
	if (Best != EUKWeaponId::None)
	{
		Equip(Best, false, nullptr);
	}
	else
	{
		Equipped = EUKWeaponId::None;
	}
}

UUKEquipmentSubsystem* UUKEquipmentSubsystem::Get(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return nullptr;
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!World) return nullptr;
	const UGameInstance* GI = World->GetGameInstance();
	return GI ? GI->GetSubsystem<UUKEquipmentSubsystem>() : nullptr;
}
