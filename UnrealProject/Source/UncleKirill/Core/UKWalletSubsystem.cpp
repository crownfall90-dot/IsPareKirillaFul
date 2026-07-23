// Copyright Uncle Kirill.
#include "UKWalletSubsystem.h"
#include "UKGameEventsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

void UUKWalletSubsystem::SetMoney(int32 Amount, bool bNotify)
{
	Money = FMath::Max(0, Amount);
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(GetGameInstance()))
	{
		E->RaiseMoneyChanged(Money);
		if (bNotify)
		{
			E->RaiseNotification(TEXT("Кошелёк"), FString::Printf(TEXT("%d ₽"), Money));
		}
	}
}

void UUKWalletSubsystem::Add(int32 Amount, const FString& Reason)
{
	Money += Amount;
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(GetGameInstance()))
	{
		E->RaiseMoneyChanged(Money);
		if (!Reason.IsEmpty())
		{
			E->RaiseNotification(Reason, FString::Printf(TEXT("+%d ₽"), Amount));
		}
	}
}

bool UUKWalletSubsystem::Spend(int32 Amount, const FString& Reason)
{
	if (Money < Amount) return false;
	Money -= Amount;
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(GetGameInstance()))
	{
		E->RaiseMoneyChanged(Money);
		if (!Reason.IsEmpty())
		{
			E->RaiseNotification(Reason, FString::Printf(TEXT("-%d ₽"), Amount));
		}
	}
	return true;
}

UUKWalletSubsystem* UUKWalletSubsystem::Get(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return nullptr;
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!World) return nullptr;
	const UGameInstance* GI = World->GetGameInstance();
	return GI ? GI->GetSubsystem<UUKWalletSubsystem>() : nullptr;
}
