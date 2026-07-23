// Copyright IsPareKirillaFul.
#include "UKKvartirnikBuilder.h"
#include "UncleKirill.h"
#include "Materials/MaterialInterface.h"

FVector AUKKvartirnikBuilder::GetSpawnPoint() const
{
	return GetActorLocation() + FVector(200.f, 180.f, 100.f);
}

FVector AUKKvartirnikBuilder::GetExitPoint() const
{
	return GetActorLocation() + FVector(200.f, 40.f, 100.f);
}

void AUKKvartirnikBuilder::BuildGeometry()
{
	const float H = 320.f;
	const FLinearColor Floor(0.18f, 0.12f, 0.08f);
	const FLinearColor Wall(0.22f, 0.16f, 0.14f);
	const FLinearColor Wood(0.40f, 0.26f, 0.14f);
	const FLinearColor Neon(0.95f, 0.35f, 0.55f);
	const FLinearColor Warm(1.0f, 0.72f, 0.45f);
	const FLinearColor Seat(0.12f, 0.10f, 0.12f);

	UMaterialInterface* MFloor = LoadKommunalkaMat(TEXT("M_Parquet"));
	UMaterialInterface* MWall = LoadKommunalkaMat(TEXT("M_WallPaint"));
	UMaterialInterface* MCeil = LoadKommunalkaMat(TEXT("M_Ceiling"));
	UMaterialInterface* MWood = LoadKommunalkaMat(TEXT("M_DoorWood"));
	UMaterialInterface* MFabric = LoadKommunalkaMat(TEXT("M_Fabric"));

	AddBox(FVector(700.f, 500.f, -10.f), FVector(1400.f, 1000.f, 20.f), Floor, true, MFloor);
	AddBox(FVector(700.f, 500.f, H + 10.f), FVector(1400.f, 1000.f, 20.f), FLinearColor(0.12f, 0.10f, 0.10f), false, MCeil);

	AddWallX(0.f, 0.f, 1400.f, H, { FOpening{ 200.f, 120.f, 0.f, DoorH } }, Wall, MWall);
	AddWallX(1000.f, 0.f, 1400.f, H, {}, Wall, MWall);
	AddWallY(0.f, 0.f, 1000.f, H, {}, Wall, MWall);
	AddWallY(1400.f, 0.f, 1000.f, H, {}, Wall, MWall);

	AddSign(200.f, -16.f, 260.f, 360.f, 70.f, Neon);

	AddBox(FVector(900.f, 780.f, 55.f), FVector(700.f, 90.f, 110.f), Wood, true, MWood);
	AddBox(FVector(900.f, 780.f, 115.f), FVector(720.f, 100.f, 10.f), FLinearColor(0.15f, 0.12f, 0.1f), false, MWood);
	AddBox(FVector(900.f, 960.f, 160.f), FVector(650.f, 30.f, 180.f), Wood, false, MWood);
	for (int32 i = 0; i < 8; ++i)
	{
		AddBox(FVector(620.f + i * 75.f, 955.f, 200.f), FVector(18.f, 18.f, 40.f), FLinearColor(0.4f + (i % 3) * 0.15f, 0.2f, 0.25f), false);
	}

	for (int32 row = 0; row < 2; ++row)
	{
		for (int32 col = 0; col < 3; ++col)
		{
			const float X = 280.f + col * 280.f;
			const float Y = 280.f + row * 260.f;
			AddBox(FVector(X, Y, 40.f), FVector(90.f, 90.f, 8.f), Wood, true, MWood);
			AddBox(FVector(X, Y, 20.f), FVector(14.f, 14.f, 40.f), Seat, false, MWood);
			AddBox(FVector(X - 55.f, Y, 22.f), FVector(36.f, 36.f, 45.f), Seat, true, MFabric);
			AddBox(FVector(X + 55.f, Y, 22.f), FVector(36.f, 36.f, 45.f), Seat, true, MFabric);
		}
	}

	AddBox(FVector(250.f, 850.f, 20.f), FVector(280.f, 200.f, 40.f), FLinearColor(0.1f, 0.1f, 0.12f));
	AddBox(FVector(250.f, 850.f, 70.f), FVector(120.f, 60.f, 60.f), FLinearColor(0.08f, 0.08f, 0.1f));

	AddCeilingLight(700.f, 500.f, H, Warm, 900.f);
	AddCeilingLight(900.f, 780.f, H, Warm, 700.f);
	AddCeilingLight(250.f, 850.f, H, Neon, 500.f);

	UE_LOG(LogUncleKirill, Log, TEXT("Kvartirnik bar built: %d pieces"), Pieces.Num());
}
