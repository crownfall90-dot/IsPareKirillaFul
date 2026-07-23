// Copyright Uncle Kirill.
#include "UKSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "UncleKirill.h"

bool UUKSaveGame::SaveToSlot(UUKSaveGame* Data, const UObject* /*WorldContextObject*/)
{
	if (!Data)
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("UKSaveGame::SaveToSlot — Data is null"));
		return false;
	}
	return UGameplayStatics::SaveGameToSlot(Data, SlotName, UserIndex);
}

UUKSaveGame* UUKSaveGame::LoadFromSlot(const UObject* /*WorldContextObject*/)
{
	if (!DoesSaveExist())
	{
		return nullptr;
	}
	return Cast<UUKSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
}

bool UUKSaveGame::ClearSlot()
{
	return UGameplayStatics::DeleteGameInSlot(SlotName, UserIndex);
}

bool UUKSaveGame::DoesSaveExist()
{
	return UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex);
}
