// Copyright Uncle Kirill.
#include "UKGameInstance.h"
#include "UKCharacterStats.h"
#include "UKSaveGame.h"
#include "UKWalletSubsystem.h"
#include "UKEquipmentSubsystem.h"
#include "GameFramework/GameUserSettings.h"
#include "Engine/Engine.h"
#include "UncleKirill.h"

void UUKGameInstance::Init()
{
	Super::Init();
	GetOrCreateCharacterStats();
	ApplyFullscreenSettings();
	UE_LOG(LogUncleKirill, Log, TEXT("UKGameInstance::Init — CharacterStats ready"));
}

void UUKGameInstance::ApplyFullscreenSettings()
{
	if (GIsEditor || !GEngine) return;

	if (UGameUserSettings* Settings = GEngine->GetGameUserSettings())
	{
		const FIntPoint Desktop = Settings->GetDesktopResolution();
		if (Desktop.X > 0 && Desktop.Y > 0)
		{
			Settings->SetScreenResolution(Desktop);
		}
		Settings->SetFullscreenMode(EWindowMode::Fullscreen);
		Settings->SetVSyncEnabled(true);
		Settings->ApplySettings(false);
		UE_LOG(LogUncleKirill, Log, TEXT("Fullscreen applied %dx%d"), Desktop.X, Desktop.Y);
	}
}

UUKCharacterStats* UUKGameInstance::GetOrCreateCharacterStats()
{
	if (!CharacterStats)
	{
		CharacterStats = NewObject<UUKCharacterStats>(this, TEXT("CharacterStats"));
		CharacterStats->ResetForNewGame();
	}
	return CharacterStats;
}

bool UUKGameInstance::Persist()
{
	UUKCharacterStats* Stats = GetOrCreateCharacterStats();
	UUKWalletSubsystem* Wallet = GetSubsystem<UUKWalletSubsystem>();
	UUKEquipmentSubsystem* Eq = GetSubsystem<UUKEquipmentSubsystem>();

	const int32 Money = Wallet ? Wallet->Money : 0;
	const TArray<int32> Owned = Eq ? Eq->CollectOwnedIds() : TArray<int32>();
	const int32 Equipped = Eq ? static_cast<int32>(Eq->Equipped) : 0;

	UUKSaveGame* Save = Stats->ToSave(Owned, Equipped, Money);
	const bool bOk = UUKSaveGame::SaveToSlot(Save);
	UE_LOG(LogUncleKirill, Log, TEXT("Persist → %s"), bOk ? TEXT("ok") : TEXT("fail"));
	return bOk;
}

bool UUKGameInstance::LoadPersisted()
{
	UUKSaveGame* Save = UUKSaveGame::LoadFromSlot();
	if (!Save) return false;

	UUKCharacterStats* Stats = GetOrCreateCharacterStats();
	Stats->FromSave(Save);

	if (UUKWalletSubsystem* Wallet = GetSubsystem<UUKWalletSubsystem>())
	{
		Wallet->SetMoney(Save->Money, false);
	}
	if (UUKEquipmentSubsystem* Eq = GetSubsystem<UUKEquipmentSubsystem>())
	{
		Eq->RestoreOwned(Save->OwnedWeapons, Save->EquippedWeapon);
	}

	UE_LOG(LogUncleKirill, Log, TEXT("LoadPersisted → level %d"), Stats->Level);
	return true;
}

bool UUKGameInstance::HasSave() const
{
	return UUKSaveGame::DoesSaveExist();
}

void UUKGameInstance::StartNewGame()
{
	if (UUKCharacterStats* Stats = GetOrCreateCharacterStats())
	{
		Stats->ResetForNewGame();
	}
	if (UUKWalletSubsystem* Wallet = GetSubsystem<UUKWalletSubsystem>())
	{
		Wallet->SetMoney(0, false);
	}
	if (UUKEquipmentSubsystem* Eq = GetSubsystem<UUKEquipmentSubsystem>())
	{
		Eq->RestoreOwned(TArray<int32>(), 0);
	}
}
