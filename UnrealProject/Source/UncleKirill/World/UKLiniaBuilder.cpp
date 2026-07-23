// Copyright IsPareKirillaFul.
#include "UKLiniaBuilder.h"
#include "UncleKirill.h"

FVector AUKLiniaBuilder::GetSpawnPoint() const
{
	return GetActorLocation() + FVector(200.f, 150.f, 100.f);
}

FVector AUKLiniaBuilder::GetExitPoint() const
{
	return GetActorLocation() + FVector(200.f, 40.f, 100.f);
}

void AUKLiniaBuilder::BuildGeometry()
{
	const float H = 420.f;
	const FLinearColor Floor(0.78f, 0.78f, 0.80f);
	const FLinearColor Wall(0.92f, 0.92f, 0.94f);
	const FLinearColor Yellow(0.95f, 0.78f, 0.12f); // фирменный акцент Евроопт/Линия
	const FLinearColor Red(0.85f, 0.12f, 0.12f);
	const FLinearColor Shelf(0.55f, 0.42f, 0.28f);
	const FLinearColor Cool(0.85f, 0.92f, 1.0f);

	// Зал 40×28 м
	AddBox(FVector(2000.f, 1400.f, -10.f), FVector(4000.f, 2800.f, 20.f), Floor);
	AddBox(FVector(2000.f, 1400.f, H + 10.f), FVector(4000.f, 2800.f, 20.f), FLinearColor(0.7f, 0.72f, 0.75f), false);

	AddWallX(0.f, 0.f, 4000.f, H, { FOpening{ 200.f, 220.f, 0.f, 280.f } }, Wall); // вход
	AddWallX(2800.f, 0.f, 4000.f, H, {}, Wall);
	AddWallY(0.f, 0.f, 2800.f, H, {}, Wall);
	AddWallY(4000.f, 0.f, 2800.f, H, {}, Wall);

	// Вывеска «ЛИНИЯ»
	AddSign(200.f, -20.f, 340.f, 420.f, 90.f, Yellow);
	AddBox(FVector(200.f, -12.f, 250.f), FVector(200.f, 6.f, 40.f), Red, false);

	// Кассы у входа
	for (int32 i = 0; i < 4; ++i)
	{
		const float X = 500.f + i * 280.f;
		AddBox(FVector(X, 220.f, 50.f), FVector(160.f, 80.f, 100.f), FLinearColor(0.2f, 0.2f, 0.22f));
		AddBox(FVector(X, 220.f, 110.f), FVector(170.f, 90.f, 12.f), Yellow, false);
	}

	// Ряды стеллажей
	for (int32 row = 0; row < 5; ++row)
	{
		const float Y = 700.f + row * 380.f;
		for (int32 col = 0; col < 6; ++col)
		{
			const float X = 600.f + col * 520.f;
			AddBox(FVector(X, Y, 90.f), FVector(360.f, 70.f, 180.f), Shelf);
			AddBox(FVector(X, Y, 40.f), FVector(360.f, 70.f, 8.f), FLinearColor(0.9f, 0.9f, 0.9f), false);
			AddBox(FVector(X, Y, 100.f), FVector(360.f, 70.f, 8.f), FLinearColor(0.9f, 0.9f, 0.9f), false);
		}
	}

	// Холодильные витрины
	for (int32 i = 0; i < 5; ++i)
	{
		AddBox(FVector(3800.f, 500.f + i * 400.f, 90.f), FVector(120.f, 280.f, 180.f), FLinearColor(0.75f, 0.82f, 0.9f));
	}

	for (int32 i = 0; i < 6; ++i)
	{
		AddCeilingLight(600.f + i * 550.f, 1400.f, H, Cool, 2400.f);
	}
	AddCeilingLight(200.f, 200.f, H, Cool, 1800.f);

	UE_LOG(LogUncleKirill, Log, TEXT("Linia (Евроопт) built: %d pieces"), Pieces.Num());
}
