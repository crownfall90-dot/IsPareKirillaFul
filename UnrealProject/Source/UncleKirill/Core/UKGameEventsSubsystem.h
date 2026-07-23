// Copyright IsPareKirillaFul.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UKTypes.h"
#include "UKGameEventsSubsystem.generated.h"

class UUKCharacterStats;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUKOnLevelUp, int32, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUKOnHealthChanged, int32, Current, int32, Max);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUKOnManaChanged, int32, Current, int32, Max);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUKOnRankChanged, EUKRank, Rank);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUKOnStatsChanged, UUKCharacterStats*, Stats);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUKOnNotification, const FString&, Title, const FString&, Description);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FUKOnPlayerDied);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUKOnMoneyChanged, int32, Money);

UCLASS()
class UNCLEKIRILL_API UUKGameEventsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnLevelUp OnLevelUp;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnHealthChanged OnHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnManaChanged OnManaChanged;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnRankChanged OnRankChanged;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnStatsChanged OnStatsChanged;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnNotification OnNotification;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnPlayerDied OnPlayerDied;
	UPROPERTY(BlueprintAssignable, Category = "Events") FUKOnMoneyChanged OnMoneyChanged;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseLevelUp(int32 Level);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseHealthChanged(int32 Current, int32 Max);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseManaChanged(int32 Current, int32 Max);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseRankChanged(EUKRank Rank);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseStatsChanged(UUKCharacterStats* Stats);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseNotification(const FString& Title, const FString& Description);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaisePlayerDied();
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Events") void RaiseMoneyChanged(int32 Money);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Events", meta = (WorldContext = "WorldContextObject"))
	static UUKGameEventsSubsystem* Get(const UObject* WorldContextObject);
};
