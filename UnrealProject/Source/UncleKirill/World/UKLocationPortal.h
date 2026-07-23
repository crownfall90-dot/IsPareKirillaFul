// Copyright IsPareKirillaFul.
// Дверь выхода: E → меню выбора локации.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UKLocationTypes.h"
#include "UKLocationPortal.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class UNCLEKIRILL_API AUKLocationPortal : public AActor
{
	GENERATED_BODY()

public:
	AUKLocationPortal();

	void SetupForLocation(EUKLocationId OwnerLocation);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|World")
	bool TryInteract(AActor* Interactor);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|World")
	EUKLocationId GetOwnerLocation() const { return OwnerLocation; }

protected:
	UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> Trigger;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> DoorMesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> HintText;

	UPROPERTY() EUKLocationId OwnerLocation = EUKLocationId::Apartment;
};
