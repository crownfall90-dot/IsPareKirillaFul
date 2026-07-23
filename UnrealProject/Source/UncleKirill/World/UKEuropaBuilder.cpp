// Copyright IsPareKirillaFul.
#include "UKEuropaBuilder.h"
#include "UncleKirill.h"

FVector AUKEuropaBuilder::GetSpawnPoint() const
{
	return GetActorLocation() + FVector(400.f, 200.f, 100.f);
}

FVector AUKEuropaBuilder::GetExitPoint() const
{
	return GetActorLocation() + FVector(400.f, 40.f, 100.f);
}

void AUKEuropaBuilder::BuildGeometry()
{
	const float H = 380.f;
	const FLinearColor Asphalt(0.12f, 0.12f, 0.13f);
	const FLinearColor Concrete(0.35f, 0.35f, 0.36f);
	const FLinearColor NeonBlue(0.25f, 0.55f, 1.0f);
	const FLinearColor NeonPink(0.95f, 0.25f, 0.55f);
	const FLinearColor Warm(1.0f, 0.85f, 0.6f);

	// Открытая площадка / двор + ангар
	AddBox(FVector(1200.f, 1000.f, -10.f), FVector(2400.f, 2000.f, 20.f), Asphalt);

	// Ангар / крытый ринг
	AddBox(FVector(1200.f, 1200.f, H + 10.f), FVector(1600.f, 1200.f, 20.f), Concrete, false);
	AddWallX(600.f, 400.f, 2000.f, H, { FOpening{ 1200.f, 300.f, 0.f, 280.f } }, Concrete);
	AddWallX(1800.f, 400.f, 2000.f, H, {}, Concrete);
	AddWallY(400.f, 600.f, 1800.f, H, {}, Concrete);
	AddWallY(2000.f, 600.f, 1800.f, H, {}, Concrete);

	// Входная арка с вывеской
	AddWallX(0.f, 200.f, 600.f, 220.f, { FOpening{ 400.f, 180.f, 0.f, 210.f } }, Concrete);
	AddSign(400.f, -16.f, 280.f, 380.f, 80.f, NeonBlue);
	AddBox(FVector(400.f, -10.f, 200.f), FVector(160.f, 6.f, 30.f), NeonPink, false);

	// Ринг / зона боя
	AddBox(FVector(1200.f, 1200.f, 8.f), FVector(700.f, 700.f, 16.f), FLinearColor(0.45f, 0.12f, 0.12f));
	AddBox(FVector(1200.f, 1200.f, 55.f), FVector(720.f, 12.f, 90.f), FLinearColor(0.9f, 0.9f, 0.9f), false); // канаты условно
	AddBox(FVector(1200.f, 850.f, 55.f), FVector(720.f, 12.f, 90.f), FLinearColor(0.9f, 0.9f, 0.9f), false);
	AddBox(FVector(850.f, 1200.f, 55.f), FVector(12.f, 720.f, 90.f), FLinearColor(0.9f, 0.9f, 0.9f), false);
	AddBox(FVector(1550.f, 1200.f, 55.f), FVector(12.f, 720.f, 90.f), FLinearColor(0.9f, 0.9f, 0.9f), false);

	// Трибуны / ящики
	for (int32 i = 0; i < 4; ++i)
	{
		AddBox(FVector(500.f + i * 120.f, 900.f, 30.f + i * 15.f), FVector(100.f, 200.f, 40.f + i * 20.f), Concrete);
	}

	// Машины у края (условные блоки)
	AddBox(FVector(300.f, 400.f, 40.f), FVector(220.f, 100.f, 80.f), FLinearColor(0.15f, 0.2f, 0.45f));
	AddBox(FVector(2100.f, 350.f, 40.f), FVector(220.f, 100.f, 80.f), FLinearColor(0.45f, 0.12f, 0.12f));

	AddCeilingLight(1200.f, 1200.f, H, Warm, 2200.f);
	AddCeilingLight(800.f, 1000.f, H, NeonBlue, 900.f);
	AddCeilingLight(1600.f, 1400.f, H, NeonPink, 900.f);
	AddCeilingLight(400.f, 200.f, 250.f, NeonBlue, 700.f);

	UE_LOG(LogUncleKirill, Log, TEXT("Europa fight yard built: %d pieces"), Pieces.Num());
}
