// Copyright IsPareKirillaFul.
#pragma once

#include "CoreMinimal.h"
#include "UKLocationTypes.generated.h"

UENUM(BlueprintType)
enum class EUKLocationId : uint8
{
	Apartment  UMETA(DisplayName = "Коммуналка"),
	Linia      UMETA(DisplayName = "Линия"),
	Kvartirnik UMETA(DisplayName = "Квартирник"),
	Europa     UMETA(DisplayName = "Европа")
};

namespace UKLocationNames
{
	FORCEINLINE FString DisplayName(EUKLocationId Id)
	{
		switch (Id)
		{
		case EUKLocationId::Linia:      return TEXT("Линия");
		case EUKLocationId::Kvartirnik: return TEXT("Квартирник");
		case EUKLocationId::Europa:     return TEXT("Европа");
		default:                        return TEXT("Коммуналка");
		}
	}

	FORCEINLINE FString Hint(EUKLocationId Id)
	{
		switch (Id)
		{
		case EUKLocationId::Linia:      return TEXT("Большой магазин Евроопт");
		case EUKLocationId::Kvartirnik: return TEXT("Любимый бар Кирилла");
		case EUKLocationId::Europa:     return TEXT("Ночные потасовки");
		default:                        return TEXT("Квартира Кирилла");
		}
	}
}
