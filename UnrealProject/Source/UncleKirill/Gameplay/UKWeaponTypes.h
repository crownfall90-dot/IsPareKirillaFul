// Copyright Uncle Kirill.
// Каталог оружия из Gameplay/PlayerEquipment.cs.
#pragma once

#include "CoreMinimal.h"
#include "UKWeaponTypes.generated.h"

UENUM(BlueprintType)
enum class EUKWeaponId : uint8
{
	None       = 0 UMETA(DisplayName = "None"),
	Knife      = 1 UMETA(DisplayName = "Knife"),
	Pipe       = 2 UMETA(DisplayName = "Pipe"),
	ShortSword = 3 UMETA(DisplayName = "ShortSword")
};

USTRUCT(BlueprintType)
struct FUKWeaponDef
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) EUKWeaponId Id = EUKWeaponId::None;
	UPROPERTY(BlueprintReadOnly) FString Title;
	/** Ключ визуального пропа (knife/mace/shortsword) — для будущего PropFactory. */
	UPROPERTY(BlueprintReadOnly) FString PropKind;
	UPROPERTY(BlueprintReadOnly) int32 Price = 0;
	UPROPERTY(BlueprintReadOnly) int32 DamageBonus = 0;
	UPROPERTY(BlueprintReadOnly) float CritBonus = 0.f;
	UPROPERTY(BlueprintReadOnly) int32 StrBonus = 0;
	UPROPERTY(BlueprintReadOnly) int32 AgiBonus = 0;
	UPROPERTY(BlueprintReadOnly) FString Blurb;
};

namespace UKWeapons
{
	inline FUKWeaponDef MakeDef(
		EUKWeaponId Id, const TCHAR* Title, const TCHAR* PropKind,
		int32 Price, int32 DamageBonus, float CritBonus,
		int32 StrBonus, int32 AgiBonus, const TCHAR* Blurb)
	{
		FUKWeaponDef D;
		D.Id = Id;
		D.Title = Title;
		D.PropKind = PropKind;
		D.Price = Price;
		D.DamageBonus = DamageBonus;
		D.CritBonus = CritBonus;
		D.StrBonus = StrBonus;
		D.AgiBonus = AgiBonus;
		D.Blurb = Blurb;
		return D;
	}

	inline const TArray<FUKWeaponDef>& Catalog()
	{
		static TArray<FUKWeaponDef> Items;
		if (Items.Num() == 0)
		{
			Items.Add(MakeDef(EUKWeaponId::Knife, TEXT("Складной нож"), TEXT("knife"),
				5000, 8, 0.02f, 1, 0, TEXT("Карманный клинок. Чуть больше урона.")));
			Items.Add(MakeDef(EUKWeaponId::Pipe, TEXT("Стальная труба"), TEXT("mace"),
				8000, 18, 0.f, 2, 0, TEXT("Тяжёлый удар. Сила +2.")));
			Items.Add(MakeDef(EUKWeaponId::ShortSword, TEXT("Короткий клинок"), TEXT("shortsword"),
				12000, 28, 0.06f, 1, 1, TEXT("Баланс и крит. Для тех, кто уже в деле.")));
		}
		return Items;
	}

	inline const FUKWeaponDef* Find(EUKWeaponId Id)
	{
		for (const FUKWeaponDef& D : Catalog())
		{
			if (D.Id == Id) return &D;
		}
		return nullptr;
	}
}
