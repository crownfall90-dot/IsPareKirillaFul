// Copyright IsPareKirillaFul.
// «Линия» — большой магазин Евроопт.
#pragma once

#include "CoreMinimal.h"
#include "UKProcBuilderBase.h"
#include "UKLiniaBuilder.generated.h"

UCLASS()
class UNCLEKIRILL_API AUKLiniaBuilder : public AUKProcBuilderBase
{
	GENERATED_BODY()

public:
	virtual EUKLocationId GetLocationId() const override { return EUKLocationId::Linia; }
	virtual FVector GetSpawnPoint() const override;
	virtual FVector GetExitPoint() const override;

protected:
	virtual void BuildGeometry() override;
};
