// Copyright IsPareKirillaFul.
#include "UKLocationPortal.h"
#include "UKLocationSubsystem.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AUKLocationPortal::AUKLocationPortal()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	RootComponent = Trigger;
	Trigger->SetBoxExtent(FVector(80.f, 80.f, 120.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(RootComponent);
	DoorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		DoorMesh->SetStaticMesh(Cube.Object);
		DoorMesh->SetRelativeScale3D(FVector(0.12f, 1.0f, 2.2f));
		DoorMesh->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	}

	HintText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Hint"));
	HintText->SetupAttachment(RootComponent);
	HintText->SetHorizontalAlignment(EHTA_Center);
	HintText->SetVerticalAlignment(EVRTA_TextCenter);
	HintText->SetWorldSize(28.f);
	HintText->SetRelativeLocation(FVector(0.f, 0.f, 160.f));
	HintText->SetText(FText::FromString(TEXT("E — Куда пойти")));
	HintText->SetTextRenderColor(FColor(240, 220, 160));
}

void AUKLocationPortal::SetupForLocation(EUKLocationId InOwner)
{
	OwnerLocation = InOwner;
	HintText->SetText(FText::FromString(
		FString::Printf(TEXT("E — Выход (%s)"), *UKLocationNames::DisplayName(OwnerLocation))));
}

bool AUKLocationPortal::TryInteract(AActor* Interactor)
{
	if (!Interactor) return false;
	if (UUKLocationSubsystem* Loc = UUKLocationSubsystem::Get(this))
	{
		Loc->ShowTravelMenu();
		return true;
	}
	return false;
}
