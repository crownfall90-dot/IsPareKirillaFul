// Copyright IsPareKirillaFul.
#include "UKProcBuilderBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AUKProcBuilderBase::AUKProcBuilderBase()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (Cube.Succeeded()) CubeMesh = Cube.Object;
	if (Mat.Succeeded()) BaseMaterial = Mat.Object;
}

void AUKProcBuilderBase::BeginPlay()
{
	Super::BeginPlay();
	Build();
}

EUKLocationId AUKProcBuilderBase::GetLocationId() const
{
	return EUKLocationId::Apartment;
}

FVector AUKProcBuilderBase::GetSpawnPoint() const
{
	return GetActorLocation() + FVector(0.f, 0.f, 100.f);
}

FVector AUKProcBuilderBase::GetExitPoint() const
{
	return GetSpawnPoint();
}

void AUKProcBuilderBase::Build()
{
	ClearPieces();
	BuildGeometry();
}

void AUKProcBuilderBase::ClearPieces()
{
	for (UStaticMeshComponent* P : Pieces)
	{
		if (IsValid(P)) P->DestroyComponent();
	}
	Pieces.Reset();
}

UMaterialInterface* AUKProcBuilderBase::LoadKommunalkaMat(const TCHAR* AssetName)
{
	const FString Path = FString::Printf(TEXT("/Game/Materials/Kommunalka/%s.%s"), AssetName, AssetName);
	return LoadObject<UMaterialInterface>(nullptr, *Path);
}

UStaticMeshComponent* AUKProcBuilderBase::AddBox(const FVector& CenterCm, const FVector& SizeCm, const FLinearColor& Color, bool bCollide, UMaterialInterface* MatOverride)
{
	if (!CubeMesh) return nullptr;

	UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this);
	C->SetMobility(EComponentMobility::Movable);
	C->RegisterComponent();
	C->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	C->SetStaticMesh(CubeMesh);
	C->SetRelativeLocation(CenterCm);
	C->SetRelativeScale3D(SizeCm / 100.f);
	C->SetCastShadow(true);

	if (bCollide)
	{
		C->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		C->SetCollisionProfileName(TEXT("BlockAll"));
	}
	else
	{
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	if (MatOverride)
	{
		C->SetMaterial(0, MatOverride);
	}
	else if (BaseMaterial)
	{
		UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		M->SetVectorParameterValue(TEXT("Color"), Color);
		C->SetMaterial(0, M);
	}

	Pieces.Add(C);
	return C;
}

void AUKProcBuilderBase::AddWallX(float Y, float X0, float X1, float H, const TArray<FOpening>& Openings, const FLinearColor& Color, UMaterialInterface* MatOverride)
{
	const float T = DefaultT;
	TArray<FOpening> Ops = Openings;
	Ops.Sort([](const FOpening& A, const FOpening& B) { return A.Center < B.Center; });

	float Cursor = X0;
	for (const FOpening& O : Ops)
	{
		const float L = O.Center - O.Width * 0.5f;
		const float R = O.Center + O.Width * 0.5f;
		if (L > Cursor)
			AddBox(FVector((Cursor + L) * 0.5f, Y, H * 0.5f), FVector(L - Cursor, T, H), Color, true, MatOverride);
		if (O.Bottom > 0.f)
			AddBox(FVector(O.Center, Y, O.Bottom * 0.5f), FVector(O.Width, T, O.Bottom), Color, true, MatOverride);
		if (O.Top < H)
			AddBox(FVector(O.Center, Y, (O.Top + H) * 0.5f), FVector(O.Width, T, H - O.Top), Color, true, MatOverride);
		Cursor = R;
	}
	if (X1 > Cursor)
		AddBox(FVector((Cursor + X1) * 0.5f, Y, H * 0.5f), FVector(X1 - Cursor, T, H), Color, true, MatOverride);
}

void AUKProcBuilderBase::AddWallY(float X, float Y0, float Y1, float H, const TArray<FOpening>& Openings, const FLinearColor& Color, UMaterialInterface* MatOverride)
{
	const float T = DefaultT;
	TArray<FOpening> Ops = Openings;
	Ops.Sort([](const FOpening& A, const FOpening& B) { return A.Center < B.Center; });

	float Cursor = Y0;
	for (const FOpening& O : Ops)
	{
		const float L = O.Center - O.Width * 0.5f;
		const float R = O.Center + O.Width * 0.5f;
		if (L > Cursor)
			AddBox(FVector(X, (Cursor + L) * 0.5f, H * 0.5f), FVector(T, L - Cursor, H), Color, true, MatOverride);
		if (O.Bottom > 0.f)
			AddBox(FVector(X, O.Center, O.Bottom * 0.5f), FVector(T, O.Width, O.Bottom), Color, true, MatOverride);
		if (O.Top < H)
			AddBox(FVector(X, O.Center, (O.Top + H) * 0.5f), FVector(T, O.Width, H - O.Top), Color, true, MatOverride);
		Cursor = R;
	}
	if (Y1 > Cursor)
		AddBox(FVector(X, (Cursor + Y1) * 0.5f, H * 0.5f), FVector(T, Y1 - Cursor, H), Color, true, MatOverride);
}

void AUKProcBuilderBase::AddCeilingLight(float X, float Y, float H, const FLinearColor& Color, float Intensity)
{
	UPointLightComponent* L = NewObject<UPointLightComponent>(this);
	L->SetMobility(EComponentMobility::Movable);
	L->RegisterComponent();
	L->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	L->SetRelativeLocation(FVector(X, Y, H - 35.f));
	L->SetIntensityUnits(ELightUnits::Lumens);
	L->SetIntensity(Intensity);
	L->SetAttenuationRadius(800.f);
	L->SetLightColor(Color);
	L->SetCastShadows(true);

	AddBox(FVector(X, Y, H - 6.f), FVector(38.f, 38.f, 8.f), FLinearColor(0.95f, 0.93f, 0.88f), false);
}

void AUKProcBuilderBase::AddSign(float X, float Y, float Z, float W, float Ht, const FLinearColor& Color)
{
	AddBox(FVector(X, Y, Z), FVector(W, 8.f, Ht), Color, false);
}
