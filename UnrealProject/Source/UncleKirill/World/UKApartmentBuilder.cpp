// Copyright IsPareKirillaFul.
#include "UKApartmentBuilder.h"
#include "UncleKirill.h"
#include "Materials/MaterialInterface.h"

namespace UKApt
{
	static const FLinearColor Wood(0.28f, 0.18f, 0.10f);
	static const FLinearColor Wall(0.55f, 0.52f, 0.47f);
	static const FLinearColor Ceil(0.60f, 0.60f, 0.58f);
	static const FLinearColor Tile(0.50f, 0.58f, 0.64f);
	static constexpr float H = 300.f;
}

FVector AUKApartmentBuilder::GetSpawnPoint() const
{
	return GetActorLocation() + FVector(280.f, 325.f, 100.f);
}

FVector AUKApartmentBuilder::GetExitPoint() const
{
	return GetActorLocation() + FVector(680.f, 325.f, 100.f);
}

void AUKApartmentBuilder::BuildGeometry()
{
	using namespace UKApt;

	UMaterialInterface* MParquet = LoadKommunalkaMat(TEXT("M_Parquet"));
	UMaterialInterface* MWall = LoadKommunalkaMat(TEXT("M_Wallpaper"));
	if (!MWall) MWall = LoadKommunalkaMat(TEXT("M_WallPaint"));
	UMaterialInterface* MCeil = LoadKommunalkaMat(TEXT("M_Ceiling"));
	UMaterialInterface* MKitchen = LoadKommunalkaMat(TEXT("M_KitchenTile"));
	UMaterialInterface* MBath = LoadKommunalkaMat(TEXT("M_BathTile"));
	UMaterialInterface* MBalcony = LoadKommunalkaMat(TEXT("M_Balcony"));
	UMaterialInterface* MDoor = LoadKommunalkaMat(TEXT("M_DoorWood"));
	UMaterialInterface* MCarpet = LoadKommunalkaMat(TEXT("M_Carpet"));
	UMaterialInterface* MMetal = LoadKommunalkaMat(TEXT("M_Metal"));
	UMaterialInterface* MFabric = LoadKommunalkaMat(TEXT("M_Fabric"));
	UMaterialInterface* MWood = LoadKommunalkaMat(TEXT("M_DoorWood"));

	// Основание + потолок
	AddBox(FVector(350.f, 390.f, -10.f), FVector(700.f, 780.f, 20.f), Wood, true, MParquet);
	AddBox(FVector(350.f, 325.f, H + 10.f), FVector(700.f, 650.f, 20.f), Ceil, false, MCeil);

	AddBox(FVector(175.f, 150.f, 1.f), FVector(350.f, 300.f, 4.f), Tile, false, MKitchen);
	AddBox(FVector(435.f, 150.f, 1.f), FVector(170.f, 300.f, 4.f), Tile, false, MBath);
	AddBox(FVector(610.f, 150.f, 1.f), FVector(180.f, 300.f, 4.f), Tile, false, MBath);
	AddBox(FVector(225.f, 715.f, 1.f), FVector(250.f, 130.f, 4.f), FLinearColor(0.35f, 0.35f, 0.36f), false, MBalcony);

	auto Door = [](float c) { return FOpening{ c, DoorW, 0.f, DoorH }; };
	auto Win  = [](float c, float w) { return FOpening{ c, w, 95.f, 215.f }; };

	AddWallX(0.f, 0.f, 700.f, H, { Win(160.f, 120.f) }, Wall, MWall);
	AddWallX(650.f, 0.f, 450.f, H, { Door(225.f), Win(360.f, 100.f) }, Wall, MWall);
	AddWallX(780.f, 100.f, 350.f, H, {}, Wall, MWall);
	AddWallY(0.f, 0.f, 650.f, H, {}, Wall, MWall);
	AddWallY(700.f, 0.f, 350.f, H, { Door(325.f) }, Wall, MWall);
	AddWallY(450.f, 350.f, 650.f, H, {}, Wall, MWall);
	AddWallY(100.f, 650.f, 780.f, H, {}, Wall, MWall);
	AddWallY(350.f, 650.f, 780.f, H, {}, Wall, MWall);

	AddWallX(300.f, 0.f, 700.f, H, { Door(175.f), Door(435.f), Door(610.f) }, Wall, MWall);
	AddWallX(350.f, 0.f, 450.f, H, { Door(225.f) }, Wall, MWall);
	AddWallY(350.f, 0.f, 300.f, H, {}, Wall, MWall);
	AddWallY(520.f, 0.f, 300.f, H, {}, Wall, MWall);

	AddBox(FVector(225.f, 780.f, 55.f), FVector(250.f, 8.f, 90.f), FLinearColor(0.55f, 0.55f, 0.58f), false, MMetal);
	AddBox(FVector(100.f, 715.f, 55.f), FVector(8.f, 130.f, 90.f), FLinearColor(0.55f, 0.55f, 0.58f), false, MMetal);
	AddBox(FVector(350.f, 715.f, 55.f), FVector(8.f, 130.f, 90.f), FLinearColor(0.55f, 0.55f, 0.58f), false, MMetal);

	AddBox(FVector(700.f, 325.f, 105.f), FVector(8.f, 90.f, 210.f), FLinearColor(0.22f, 0.14f, 0.08f), false, MDoor);

	const FLinearColor Warm(1.0f, 0.90f, 0.76f);
	const FLinearColor Cool(0.82f, 0.90f, 1.0f);
	AddCeilingLight(225.f, 500.f, H, Warm, 1400.f);
	AddCeilingLight(175.f, 150.f, H, Warm, 1200.f);
	AddCeilingLight(435.f, 150.f, H, Cool, 900.f);
	AddCeilingLight(610.f, 150.f, H, Cool, 750.f);
	AddCeilingLight(350.f, 325.f, H, Warm, 1100.f);

	FurnishMats(MWood, MFabric, MCarpet, MMetal, MDoor);
	UE_LOG(LogUncleKirill, Log, TEXT("Apartment built with kommunalka materials: %d pieces"), Pieces.Num());
}

void AUKApartmentBuilder::Furnish()
{
	FurnishMats(nullptr, nullptr, nullptr, nullptr, nullptr);
}

void AUKApartmentBuilder::FurnishMats(UMaterialInterface* MWood, UMaterialInterface* MFabric, UMaterialInterface* MCarpet, UMaterialInterface* MMetal, UMaterialInterface* MDoor)
{
	const FLinearColor Frame(0.35f, 0.25f, 0.16f);
	const FLinearColor Sheet(0.90f, 0.88f, 0.82f);
	const FLinearColor Blanket(0.45f, 0.16f, 0.16f);
	const FLinearColor Dark(0.18f, 0.18f, 0.21f);
	const FLinearColor Wood2(0.45f, 0.32f, 0.20f);
	const FLinearColor White(0.94f, 0.94f, 0.93f);
	const FLinearColor Steel(0.62f, 0.64f, 0.68f);
	const FLinearColor Rug(0.30f, 0.36f, 0.48f);
	const FLinearColor Glass(0.62f, 0.76f, 0.95f);

	AddBox(FVector(120.f, 560.f, 25.f), FVector(200.f, 140.f, 40.f), Frame, true, MWood);
	AddBox(FVector(120.f, 560.f, 52.f), FVector(190.f, 130.f, 18.f), Sheet);
	AddBox(FVector(120.f, 610.f, 60.f), FVector(180.f, 70.f, 14.f), Blanket, false, MFabric);
	AddBox(FVector(120.f, 505.f, 66.f), FVector(120.f, 34.f, 20.f), White, false);
	AddBox(FVector(60.f, 400.f, 105.f), FVector(90.f, 55.f, 210.f), Wood2, true, MDoor);
	AddBox(FVector(320.f, 480.f, 40.f), FVector(120.f, 60.f, 8.f), Wood2, true, MWood);
	AddBox(FVector(320.f, 480.f, 20.f), FVector(16.f, 16.f, 40.f), Dark, false, MWood);
	AddBox(FVector(320.f, 530.f, 22.f), FVector(44.f, 44.f, 45.f), Dark, true, MWood);
	AddBox(FVector(250.f, 500.f, 2.f), FVector(200.f, 180.f, 4.f), Rug, false, MCarpet);

	AddBox(FVector(180.f, 720.f, 22.f), FVector(40.f, 40.f, 45.f), Dark, true, MWood);
	AddBox(FVector(280.f, 720.f, 25.f), FVector(50.f, 40.f, 50.f), Wood2, true, MWood);

	AddBox(FVector(160.f, 40.f, 45.f), FVector(280.f, 60.f, 90.f), Dark, true, MWood);
	AddBox(FVector(160.f, 45.f, 96.f), FVector(285.f, 58.f, 8.f), White, false);
	AddBox(FVector(100.f, 40.f, 100.f), FVector(60.f, 46.f, 14.f), Steel, false, MMetal);
	AddBox(FVector(220.f, 42.f, 100.f), FVector(60.f, 50.f, 16.f), Dark, false);
	AddBox(FVector(310.f, 230.f, 95.f), FVector(60.f, 60.f, 190.f), White, true, MMetal);
	AddBox(FVector(120.f, 200.f, 40.f), FVector(90.f, 90.f, 8.f), Wood2, true, MWood);

	AddBox(FVector(400.f, 90.f, 30.f), FVector(140.f, 78.f, 60.f), White);
	AddBox(FVector(400.f, 90.f, 42.f), FVector(120.f, 60.f, 30.f), Glass, false);
	AddBox(FVector(490.f, 40.f, 85.f), FVector(50.f, 45.f, 20.f), White);

	AddBox(FVector(570.f, 60.f, 30.f), FVector(45.f, 60.f, 60.f), White);
	AddBox(FVector(570.f, 35.f, 80.f), FVector(45.f, 22.f, 40.f), White, false);
	AddBox(FVector(660.f, 60.f, 80.f), FVector(45.f, 40.f, 18.f), White, false);

	AddBox(FVector(620.f, 325.f, 40.f), FVector(80.f, 35.f, 80.f), Wood2, true, MWood);
}
