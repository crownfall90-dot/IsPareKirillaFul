// Copyright IsPareKirillaFul.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UKGameMode.generated.h"

UCLASS()
class UNCLEKIRILL_API AUKGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AUKGameMode();

	virtual void BeginPlay() override;

protected:
	void EnsureBasicLighting();
};
