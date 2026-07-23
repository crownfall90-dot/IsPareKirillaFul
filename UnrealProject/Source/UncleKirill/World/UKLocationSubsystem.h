// Copyright IsPareKirillaFul.
// Переключение сюжетных локаций в одном мире.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UKLocationTypes.h"
#include "UKLocationSubsystem.generated.h"

class AUKProcBuilderBase;
class AUKLocationPortal;
class UUKTravelWidget;

UCLASS()
class UNCLEKIRILL_API UUKLocationSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|World")
	EUKLocationId GetCurrentLocation() const { return CurrentLocation; }

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|World")
	void EnsureStarterLocations();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|World")
	void TravelTo(EUKLocationId LocationId);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|World")
	void ShowTravelMenu();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|World")
	void HideTravelMenu();

	UFUNCTION(BlueprintPure, Category = "UncleKirill|World", meta = (WorldContext = "WorldContextObject"))
	static UUKLocationSubsystem* Get(const UObject* WorldContextObject);

protected:
	AUKProcBuilderBase* GetOrSpawn(EUKLocationId Id);
	FVector OriginFor(EUKLocationId Id) const;
	void SpawnPortalAt(AUKProcBuilderBase* Loc);
	void TeleportPlayer(const FVector& WorldPos);

	UPROPERTY() TObjectPtr<AUKProcBuilderBase> Apartment;
	UPROPERTY() TObjectPtr<AUKProcBuilderBase> Linia;
	UPROPERTY() TObjectPtr<AUKProcBuilderBase> Kvartirnik;
	UPROPERTY() TObjectPtr<AUKProcBuilderBase> Europa;

	UPROPERTY() TObjectPtr<UUKTravelWidget> TravelWidget;

	EUKLocationId CurrentLocation = EUKLocationId::Apartment;
	bool bBootstrapped = false;
};
