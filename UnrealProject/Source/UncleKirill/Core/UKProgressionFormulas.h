// Copyright Uncle Kirill.
// Порт Progression/ProgressionFormulas.cs — все игровые формулы прогрессии и боя.
// Статический класс Unity -> UBlueprintFunctionLibrary (доступно из C++ и Blueprint).
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UKTypes.h"
#include "UKProgressionFormulas.generated.h"

UCLASS()
class UNCLEKIRILL_API UUKProgressionFormulas : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Опыт до следующего уровня: floor(100 * 1.28^(level-1)). */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Progression")
	static int32 ExpToNextLevel(int32 Level);

	/** Опыт за убийство врага данного типа. */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Progression")
	static int32 ExpForEnemy(EUKEnemyType Type);

	/** Очки характеристик за уровень: 2 (+1 каждый 5-й уровень). */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Progression")
	static int32 PointsOnLevelUp(int32 NewLevel);

	/** Очки характеристик за повышение ранга. */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Progression")
	static int32 PointsOnRankUp(EUKRank Rank);

	/** Расчёт производных боевых статов из первичных характеристик. */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Progression")
	static FUKCombatStats GetCombatStats(int32 STR, int32 VIT, int32 AGI, int32 INT, int32 PER, int32 Level);

	/** Бросок атаки: возвращает урон, OutCrit = был ли крит. ExtraCritChance — доп. шанс. */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Progression")
	static int32 RollAttack(const FUKCombatStats& Stats, bool& OutCrit, float ExtraCritChance = 0.f);

	/** Входящий урон с учётом DamageTakenMult (минимум 1). */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Progression")
	static int32 ApplyIncoming(int32 Raw, const FUKCombatStats& Stats);

	/** Пересчёт HP/MP с сохранением текущего процента (при апе VIT/INT). */
	static void RecalcVitals(int32& MaxHP, int32& MaxMP, int32& HP, int32& MP, int32 VIT, int32 INT, int32 Level);
};
