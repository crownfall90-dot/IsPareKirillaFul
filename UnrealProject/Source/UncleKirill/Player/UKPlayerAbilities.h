// Copyright Uncle Kirill.
// Порт PlayerAbilities.cs → UActorComponent.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UKPlayerAbilities.generated.h"

class AUKCharacter;
class UUKCharacterStats;

UCLASS(ClassGroup = (UncleKirill), meta = (BlueprintSpawnableComponent))
class UNCLEKIRILL_API UUKPlayerAbilities : public UActorComponent
{
	GENERATED_BODY()

public:
	UUKPlayerAbilities();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash") float DashSpeed = 2200.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash") float DashDuration = 0.18f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash") float DashCooldown = 1.1f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barrier") float BarrierDuration = 4.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barrier") int32 BarrierCost = 15;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Abilities") bool IsDashing() const { return DashLeft > 0.f; }
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Abilities") bool HasBarrier() const { return BarrierLeft > 0.f; }
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Abilities") float BarrierDamageMult() const { return HasBarrier() ? 0.45f : 1.f; }

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Abilities") void TryDash(bool bIsRunning, const FVector2D& MoveAxis);
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Abilities") void TryHeal();
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Abilities") void TrySkillWave();
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Abilities") void TryBarrier();

	void BindStats(UUKCharacterStats* InStats);

private:
	int32 ModifyIncoming(int32 Damage) const;
	void BindModifier();
	void UnbindModifier();

	TWeakObjectPtr<AUKCharacter> OwnerChar;
	TWeakObjectPtr<UUKCharacterStats> Stats;

	float DashCd = 0.f;
	float DashLeft = 0.f;
	FVector DashDir = FVector::ZeroVector;
	float BarrierLeft = 0.f;
};
