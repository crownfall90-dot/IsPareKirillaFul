// Copyright IsPareKirillaFul.
#include "UKLocationSubsystem.h"
#include "UKUISubsystem.h"
#include "UKApartmentBuilder.h"
#include "UKLiniaBuilder.h"
#include "UKKvartirnikBuilder.h"
#include "UKEuropaBuilder.h"
#include "UKLocationPortal.h"
#include "UKTravelWidget.h"
#include "UKCharacter.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "UncleKirill.h"

void UUKLocationSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

UUKLocationSubsystem* UUKLocationSubsystem::Get(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return nullptr;
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!World) return nullptr;
	const UGameInstance* GI = World->GetGameInstance();
	return GI ? GI->GetSubsystem<UUKLocationSubsystem>() : nullptr;
}

FVector UUKLocationSubsystem::OriginFor(EUKLocationId Id) const
{
	switch (Id)
	{
	case EUKLocationId::Linia:      return FVector(50000.f, 0.f, 0.f);
	case EUKLocationId::Kvartirnik: return FVector(0.f, 50000.f, 0.f);
	case EUKLocationId::Europa:     return FVector(-50000.f, 0.f, 0.f);
	default:                        return FVector(-350.f, -325.f, 0.f);
	}
}

AUKProcBuilderBase* UUKLocationSubsystem::GetOrSpawn(EUKLocationId Id)
{
	UWorld* World = GetWorld();
	if (!World) return nullptr;

	TObjectPtr<AUKProcBuilderBase>* Slot = nullptr;
	UClass* Cls = nullptr;
	switch (Id)
	{
	case EUKLocationId::Linia:
		Slot = &Linia; Cls = AUKLiniaBuilder::StaticClass(); break;
	case EUKLocationId::Kvartirnik:
		Slot = &Kvartirnik; Cls = AUKKvartirnikBuilder::StaticClass(); break;
	case EUKLocationId::Europa:
		Slot = &Europa; Cls = AUKEuropaBuilder::StaticClass(); break;
	default:
		Slot = &Apartment; Cls = AUKApartmentBuilder::StaticClass(); break;
	}

	if (*Slot) return Slot->Get();

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AUKProcBuilderBase* Built = World->SpawnActor<AUKProcBuilderBase>(Cls, OriginFor(Id), FRotator::ZeroRotator, Params);
	*Slot = Built;
	if (Built)
	{
		SpawnPortalAt(Built);
	}
	return Built;
}

void UUKLocationSubsystem::SpawnPortalAt(AUKProcBuilderBase* Loc)
{
	if (!Loc) return;
	UWorld* World = GetWorld();
	if (!World) return;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AUKLocationPortal* Portal = World->SpawnActor<AUKLocationPortal>(
		AUKLocationPortal::StaticClass(),
		Loc->GetExitPoint(),
		FRotator::ZeroRotator,
		Params);
	if (Portal)
	{
		Portal->SetupForLocation(Loc->GetLocationId());
	}
}

void UUKLocationSubsystem::EnsureStarterLocations()
{
	if (bBootstrapped) return;
	bBootstrapped = true;

	AUKProcBuilderBase* Apt = GetOrSpawn(EUKLocationId::Apartment);
	CurrentLocation = EUKLocationId::Apartment;
	if (Apt)
	{
		TeleportPlayer(Apt->GetSpawnPoint());
	}
}

void UUKLocationSubsystem::TeleportPlayer(const FVector& WorldPos)
{
	UWorld* World = GetWorld();
	if (!World) return;
	if (APawn* Pawn = UGameplayStatics::GetPlayerPawn(World, 0))
	{
		Pawn->SetActorLocation(WorldPos, false, nullptr, ETeleportType::TeleportPhysics);
		if (AUKCharacter* Char = Cast<AUKCharacter>(Pawn))
		{
			Char->TeleportToLocation(WorldPos);
		}
	}
}

void UUKLocationSubsystem::TravelTo(EUKLocationId LocationId)
{
	HideTravelMenu();

	AUKProcBuilderBase* Loc = GetOrSpawn(LocationId);
	if (!Loc)
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("TravelTo failed: %d"), static_cast<int32>(LocationId));
		return;
	}

	CurrentLocation = LocationId;
	TeleportPlayer(Loc->GetSpawnPoint());

	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->ShowObjective(UKLocationNames::DisplayName(LocationId));
		UI->ShowHudMessage(UKLocationNames::Hint(LocationId));
	}

	UE_LOG(LogUncleKirill, Log, TEXT("Traveled to %s"), *UKLocationNames::DisplayName(LocationId));
}

void UUKLocationSubsystem::ShowTravelMenu()
{
	UWorld* World = GetWorld();
	if (!World) return;
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		if (UI->IsMainMenuOpen() || UI->IsPauseMenuOpen()) return;
	}

	if (!TravelWidget)
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0))
		{
			TravelWidget = CreateWidget<UUKTravelWidget>(PC, UUKTravelWidget::StaticClass());
		}
	}
	if (TravelWidget)
	{
		TravelWidget->RefreshForCurrent(CurrentLocation);
		if (!TravelWidget->IsInViewport())
		{
			TravelWidget->AddToViewport(80);
		}
		if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
		{
			// Курсор для выбора локации
			if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0))
			{
				FInputModeGameAndUI Mode;
				Mode.SetWidgetToFocus(TravelWidget->TakeWidget());
				Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
				PC->SetInputMode(Mode);
				PC->bShowMouseCursor = true;
				PC->SetPause(true);
			}
		}
	}
}

void UUKLocationSubsystem::HideTravelMenu()
{
	if (TravelWidget)
	{
		TravelWidget->RemoveFromParent();
		TravelWidget = nullptr;
	}
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->SyncInputMode();
	}
}
