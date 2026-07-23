// Copyright IsPareKirillaFul.
// «Квартирник» — любимый бар Кирилла.
#pragma once

#include "CoreMinimal.h"
#include "UKProcBuilderBase.h"
#include "UKKvartirnikBuilder.generated.h"

UCLASS()
class UNCLEKIRILL_API AUKKvartirnikBuilder : public AUKProcBuilderBase
{
	GENERATED_BODY()

public:
	virtual EUKLocationId GetLocationId() const override { return EUKLocationId::Kvartirnik; }
	virtual FVector GetSpawnPoint() const override;
	virtual FVector GetExitPoint() const override;

protected:
	virtual void BuildGeometry() override;
};
