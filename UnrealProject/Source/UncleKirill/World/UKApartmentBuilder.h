// Copyright IsPareKirillaFul.
// Коммуналка Кирилла: комната (кровать/шкаф/стол + балкон), кухня, коридор, туалет, ванна, выход.
#pragma once

#include "CoreMinimal.h"
#include "UKProcBuilderBase.h"
#include "UKApartmentBuilder.generated.h"

class UMaterialInterface;

UCLASS()
class UNCLEKIRILL_API AUKApartmentBuilder : public AUKProcBuilderBase
{
	GENERATED_BODY()

public:
	virtual EUKLocationId GetLocationId() const override { return EUKLocationId::Apartment; }
	virtual FVector GetSpawnPoint() const override;
	virtual FVector GetExitPoint() const override;

protected:
	virtual void BuildGeometry() override;
	void Furnish();
	void FurnishMats(UMaterialInterface* MWood, UMaterialInterface* MFabric, UMaterialInterface* MCarpet, UMaterialInterface* MMetal, UMaterialInterface* MDoor);
};
