// Copyright Uncle Kirill.
// Порт Gameplay/PlayerEquipment.cs (логика владения/бонусов; визуал пропа — позже).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UKWeaponTypes.h"
#include "UKEquipmentSubsystem.generated.h"

class UUKCharacterStats;

UCLASS()
class UNCLEKIRILL_API UUKEquipmentSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "UncleKirill|Equipment")
	EUKWeaponId Equipped = EUKWeaponId::None;

	UPROPERTY(BlueprintReadOnly, Category = "UncleKirill|Equipment")
	TArray<int32> OwnedWeapons;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Equipment")
	bool Owns(EUKWeaponId Id) const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Equipment")
	TArray<int32> CollectOwnedIds() const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Equipment")
	void RestoreOwned(const TArray<int32>& OwnedIds, int32 EquippedId);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Equipment")
	bool FindDef(EUKWeaponId Id, FUKWeaponDef& OutDef) const;

	/** Первое ещё не купленное оружие из каталога. */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Equipment")
	bool NextUnowned(FUKWeaponDef& OutDef) const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Equipment")
	bool Purchase(EUKWeaponId Id, UUKCharacterStats* Stats);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Equipment")
	void Equip(EUKWeaponId Id, bool bApplyStatBonuses, UUKCharacterStats* Stats = nullptr);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Equipment")
	int32 ModifyDamage(int32 BaseDamage) const;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Equipment")
	float ExtraCritChance() const;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Equipment", meta = (WorldContext = "WorldContextObject"))
	static UUKEquipmentSubsystem* Get(const UObject* WorldContextObject);

private:
	void EquipBestOwned();
};
