// Copyright IsPareKirillaFul.
// «Европа» — место ночных потасовок Кирилла.
#pragma once

#include "CoreMinimal.h"
#include "UKProcBuilderBase.h"
#include "UKEuropaBuilder.generated.h"

UCLASS()
class UNCLEKIRILL_API AUKEuropaBuilder : public AUKProcBuilderBase
{
	GENERATED_BODY()

public:
	virtual EUKLocationId GetLocationId() const override { return EUKLocationId::Europa; }
	virtual FVector GetSpawnPoint() const override;
	virtual FVector GetExitPoint() const override;

protected:
	virtual void BuildGeometry() override;
};
