// Copyright IsPareKirillaFul.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "UKTypes.h"
#include "UKSaveGame.generated.h"

UCLASS(BlueprintType)
class UNCLEKIRILL_API UUKSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr const TCHAR* SlotName = TEXT("ispare_kirill_v2");
	static constexpr int32 UserIndex = 0;

	UPROPERTY(VisibleAnywhere, Category = "Progression") int32 Level = 1;
	UPROPERTY(VisibleAnywhere, Category = "Progression") int32 Experience = 0;
	UPROPERTY(VisibleAnywhere, Category = "Progression") int32 FreeStatPoints = 0;

	UPROPERTY(VisibleAnywhere, Category = "Stats") int32 STR = 10;
	UPROPERTY(VisibleAnywhere, Category = "Stats") int32 VIT = 10;
	UPROPERTY(VisibleAnywhere, Category = "Stats") int32 AGI = 10;
	UPROPERTY(VisibleAnywhere, Category = "Stats") int32 INT = 10;
	UPROPERTY(VisibleAnywhere, Category = "Stats") int32 PER = 10;

	UPROPERTY(VisibleAnywhere, Category = "Vitals") int32 CurrentHP = 100;
	UPROPERTY(VisibleAnywhere, Category = "Vitals") int32 CurrentMP = 50;

	UPROPERTY(VisibleAnywhere, Category = "Rank") EUKRank Rank = EUKRank::E;

	UPROPERTY(VisibleAnywhere, Category = "Equipment") TArray<int32> OwnedWeapons;
	UPROPERTY(VisibleAnywhere, Category = "Equipment") int32 EquippedWeapon = 0;
	UPROPERTY(VisibleAnywhere, Category = "Economy") int32 Money = 0;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Save", meta = (WorldContext = "WorldContextObject"))
	static bool SaveToSlot(UUKSaveGame* Data, const UObject* WorldContextObject = nullptr);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Save", meta = (WorldContext = "WorldContextObject"))
	static UUKSaveGame* LoadFromSlot(const UObject* WorldContextObject = nullptr);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Save")
	static bool ClearSlot();

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Save")
	static bool DoesSaveExist();
};
