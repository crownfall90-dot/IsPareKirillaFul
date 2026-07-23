// Copyright IsPareKirillaFul.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UKLocationTypes.h"
#include "UKProcBuilderBase.generated.h"

class UStaticMesh;
class UMaterialInterface;
class UStaticMeshComponent;

/** Проём в стене (дверь/окно) для процедурных билдеров. */
struct FUKWallOpening
{
	float Center = 0.f;
	float Width = 0.f;
	float Bottom = 0.f;
	float Top = 0.f;
};

UCLASS(Abstract)
class UNCLEKIRILL_API AUKProcBuilderBase : public AActor
{
	GENERATED_BODY()

public:
	AUKProcBuilderBase();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|World")
	virtual void Build();

	UFUNCTION(BlueprintPure, Category = "UncleKirill|World")
	virtual FVector GetSpawnPoint() const;

	virtual EUKLocationId GetLocationId() const;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|World")
	virtual FVector GetExitPoint() const;

protected:
	static constexpr float DefaultH = 300.f;
	static constexpr float DefaultT = 14.f;
	static constexpr float DoorW = 100.f;
	static constexpr float DoorH = 212.f;

	using FOpening = FUKWallOpening;

	UPROPERTY() TObjectPtr<UStaticMesh> CubeMesh;
	UPROPERTY() TObjectPtr<UMaterialInterface> BaseMaterial;
	UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Pieces;

	void ClearPieces();
	/** MatOverride: /Game/Materials/Kommunalka/M_*; Color used only as fallback tint. */
	UStaticMeshComponent* AddBox(const FVector& CenterCm, const FVector& SizeCm, const FLinearColor& Color, bool bCollide = true, UMaterialInterface* MatOverride = nullptr);
	void AddWallX(float Y, float X0, float X1, float H, const TArray<FOpening>& Openings, const FLinearColor& Color, UMaterialInterface* MatOverride = nullptr);
	void AddWallY(float X, float Y0, float Y1, float H, const TArray<FOpening>& Openings, const FLinearColor& Color, UMaterialInterface* MatOverride = nullptr);
	void AddCeilingLight(float X, float Y, float H, const FLinearColor& Color, float Intensity);
	void AddSign(float X, float Y, float Z, float W, float Ht, const FLinearColor& Color);

	static UMaterialInterface* LoadKommunalkaMat(const TCHAR* AssetName);

	virtual void BuildGeometry() {}
};
