// Copyright IsPareKirillaFul.
#include "UKGameEventsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

void UUKGameEventsSubsystem::RaiseLevelUp(int32 Level) { OnLevelUp.Broadcast(Level); }
void UUKGameEventsSubsystem::RaiseHealthChanged(int32 Current, int32 Max) { OnHealthChanged.Broadcast(Current, Max); }
void UUKGameEventsSubsystem::RaiseManaChanged(int32 Current, int32 Max) { OnManaChanged.Broadcast(Current, Max); }
void UUKGameEventsSubsystem::RaiseRankChanged(EUKRank Rank) { OnRankChanged.Broadcast(Rank); }
void UUKGameEventsSubsystem::RaiseStatsChanged(UUKCharacterStats* Stats) { OnStatsChanged.Broadcast(Stats); }
void UUKGameEventsSubsystem::RaiseNotification(const FString& Title, const FString& Description) { OnNotification.Broadcast(Title, Description); }
void UUKGameEventsSubsystem::RaisePlayerDied() { OnPlayerDied.Broadcast(); }
void UUKGameEventsSubsystem::RaiseMoneyChanged(int32 Money) { OnMoneyChanged.Broadcast(Money); }

UUKGameEventsSubsystem* UUKGameEventsSubsystem::Get(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return nullptr;
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!World) return nullptr;
	const UGameInstance* GI = World->GetGameInstance();
	return GI ? GI->GetSubsystem<UUKGameEventsSubsystem>() : nullptr;
}
