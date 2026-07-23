// Copyright Uncle Kirill.
// Порт Core/CharacterStats.cs (ScriptableObject) → UObject с runtime-состоянием.
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UKTypes.h"
#include "UKCharacterStats.generated.h"

class UUKSaveGame;
class UUKGameEventsSubsystem;

UENUM(BlueprintType)
enum class EUKStatName : uint8
{
	STR UMETA(DisplayName = "STR"),
	VIT UMETA(DisplayName = "VIT"),
	AGI UMETA(DisplayName = "AGI"),
	INT UMETA(DisplayName = "INT"),
	PER UMETA(DisplayName = "PER")
};

/** Живые статы персонажа. Владелец — обычно UUKGameInstance. */
UCLASS(BlueprintType)
class UNCLEKIRILL_API UUKCharacterStats : public UObject
{
	GENERATED_BODY()

public:
	/** Модификатор входящего урона (рывок/барьер). */
	TFunction<int32(int32)> IncomingDamageModifier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base Stats") int32 STR = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base Stats") int32 VIT = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base Stats") int32 AGI = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base Stats") int32 INT = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base Stats") int32 PER = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression") int32 Level = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression") int32 Experience = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression") int32 ExperienceToNextLevel = 100;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression") int32 FreeStatPoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived") int32 MaxHP = 100;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived") int32 MaxMP = 50;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived") int32 CurrentHP = 100;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Derived") int32 CurrentMP = 50;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rank") EUKRank Rank = EUKRank::E;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Stats")
	FUKCombatStats GetCombat() const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void ResetForNewGame();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void RecalculateDerived(bool bPreserveRatio = true);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void AddExperience(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void IncreaseStat(EUKStatName Stat);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void TakeDamage(int32 RawDamage);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void TakeDamageRaw(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void Heal(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void SetRank(EUKRank NewRank);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	UUKSaveGame* ToSave(
		const TArray<int32>& OwnedWeapons,
		int32 EquippedWeapon,
		int32 Money) const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Stats")
	void FromSave(const UUKSaveGame* Data);

private:
	void LevelUp();
	UUKGameEventsSubsystem* Events() const;
};
