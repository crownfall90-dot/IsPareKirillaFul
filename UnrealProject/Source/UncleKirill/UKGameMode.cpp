// Copyright IsPareKirillaFul.
#include "UKGameMode.h"
#include "UKCharacter.h"
#include "UKPlayerController.h"
#include "UKUISubsystem.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "EngineUtils.h"
#include "UncleKirill.h"

AUKGameMode::AUKGameMode()
{
	DefaultPawnClass = AUKCharacter::StaticClass();
	PlayerControllerClass = AUKPlayerController::StaticClass();
}

void AUKGameMode::BeginPlay()
{
	Super::BeginPlay();

#if !UE_BUILD_SHIPPING
	GAreScreenMessagesEnabled = false;
#endif

	EnsureBasicLighting();

	// Плавный boot: loading → прогресс → fade в главное меню.
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->StartBootFlow();
	}
}

void AUKGameMode::EnsureBasicLighting()
{
	UWorld* World = GetWorld();
	if (!World) return;

	bool bHasSky = false;
	for (TActorIterator<ASkyLight> It(World); It; ++It) { bHasSky = true; break; }
	if (!bHasSky)
	{
		FActorSpawnParameters Params;
		Params.Name = TEXT("UK_SunSky");
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ASkyLight* Sky = World->SpawnActor<ASkyLight>(
			ASkyLight::StaticClass(), FVector(0.f, 0.f, 300.f), FRotator::ZeroRotator, Params);
		if (Sky && Sky->GetLightComponent())
		{
			Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
			Sky->GetLightComponent()->SetIntensity(0.7f);
		}
	}
}
