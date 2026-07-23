// Copyright Uncle Kirill.
#include "UKPlayerAbilities.h"
#include "UKCharacter.h"
#include "UKCharacterStats.h"
#include "UKProgressionFormulas.h"
#include "UKGameEventsSubsystem.h"
#include "UKEquipmentSubsystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"

UUKPlayerAbilities::UUKPlayerAbilities()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UUKPlayerAbilities::BeginPlay()
{
	Super::BeginPlay();
	OwnerChar = Cast<AUKCharacter>(GetOwner());
	if (OwnerChar.IsValid() && OwnerChar->Stats)
	{
		BindStats(OwnerChar->Stats);
	}
}

void UUKPlayerAbilities::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnbindModifier();
	Super::EndPlay(EndPlayReason);
}

void UUKPlayerAbilities::BindStats(UUKCharacterStats* InStats)
{
	UnbindModifier();
	Stats = InStats;
	BindModifier();
}

void UUKPlayerAbilities::BindModifier()
{
	if (!Stats.IsValid()) return;
	Stats->IncomingDamageModifier = [this](int32 Dmg) { return ModifyIncoming(Dmg); };
}

void UUKPlayerAbilities::UnbindModifier()
{
	if (Stats.IsValid())
	{
		Stats->IncomingDamageModifier = nullptr;
	}
}

int32 UUKPlayerAbilities::ModifyIncoming(int32 Damage) const
{
	if (IsDashing()) return 0;
	return FMath::Max(0, FMath::RoundToInt(Damage * BarrierDamageMult()));
}

void UUKPlayerAbilities::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AUKCharacter* Char = OwnerChar.Get();
	if (!Char || Char->IsGameplayPaused()) return;

	DashCd = FMath::Max(0.f, DashCd - DeltaTime);
	BarrierLeft = FMath::Max(0.f, BarrierLeft - DeltaTime);

	if (DashLeft > 0.f)
	{
		DashLeft -= DeltaTime;
		if (!DashDir.IsNearlyZero())
		{
			Char->SetActorRotation(DashDir.Rotation());
		}
		FVector Motion = DashDir * DashSpeed * DeltaTime;
		Motion.Z = -200.f * DeltaTime;
		Char->AddActorWorldOffset(Motion, true);
	}
}

void UUKPlayerAbilities::TryDash(bool bIsRunning, const FVector2D& MoveAxis)
{
	AUKCharacter* Char = OwnerChar.Get();
	if (!Char || DashCd > 0.f || DashLeft > 0.f) return;

	const bool bMoving = MoveAxis.Size() > 0.1f;
	if (!bMoving || !bIsRunning) return;

	FVector Dir = Char->GetCameraFlatForward();
	if (Dir.IsNearlyZero())
	{
		Dir = Char->GetActorForwardVector();
		Dir.Z = 0.f;
		Dir.Normalize();
	}

	Char->SetActorRotation(Dir.Rotation());
	DashDir = Dir;
	DashLeft = DashDuration;
	DashCd = DashCooldown;

	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
	{
		E->RaiseNotification(TEXT("Рывок"), TEXT(""));
	}
}

void UUKPlayerAbilities::TryHeal()
{
	AUKCharacter* Char = OwnerChar.Get();
	UUKCharacterStats* S = Stats.Get();
	if (!Char || !S) return;

	const FUKCombatStats CS = S->GetCombat();
	if (S->CurrentMP < CS.HealCost)
	{
		if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
		{
			E->RaiseNotification(TEXT("Лечение"), TEXT("Недостаточно MP"));
		}
		return;
	}

	S->CurrentMP -= CS.HealCost;
	S->Heal(CS.HealAmount);
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
	{
		E->RaiseManaChanged(S->CurrentMP, S->MaxMP);
		E->RaiseNotification(TEXT("Лечение"), FString::Printf(TEXT("HP +%d"), CS.HealAmount));
	}
}

void UUKPlayerAbilities::TrySkillWave()
{
	AUKCharacter* Char = OwnerChar.Get();
	UUKCharacterStats* S = Stats.Get();
	if (!Char || !S) return;

	const FUKCombatStats CS = S->GetCombat();
	if (S->CurrentMP < CS.SkillCost)
	{
		if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
		{
			E->RaiseNotification(TEXT("Навык"), TEXT("Недостаточно MP"));
		}
		return;
	}

	S->CurrentMP -= CS.SkillCost;
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
	{
		E->RaiseManaChanged(S->CurrentMP, S->MaxMP);
		E->RaiseNotification(TEXT("Волна"), TEXT("Выброс энергии"));
	}
}

void UUKPlayerAbilities::TryBarrier()
{
	AUKCharacter* Char = OwnerChar.Get();
	UUKCharacterStats* S = Stats.Get();
	if (!Char || !S) return;

	if (S->CurrentMP < BarrierCost)
	{
		if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
		{
			E->RaiseNotification(TEXT("Барьер"), TEXT("Недостаточно MP"));
		}
		return;
	}

	S->CurrentMP -= BarrierCost;
	BarrierLeft = BarrierDuration;
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(Char))
	{
		E->RaiseManaChanged(S->CurrentMP, S->MaxMP);
		E->RaiseNotification(TEXT("Барьер"), FString::Printf(TEXT("%.0fс · −55%% урона"), BarrierDuration));
	}
}
