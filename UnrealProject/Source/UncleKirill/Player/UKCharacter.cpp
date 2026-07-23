// Copyright Uncle Kirill.
#include "UKCharacter.h"
#include "UKPlayerAbilities.h"
#include "UKPlayerController.h"
#include "UKCharacterStats.h"
#include "UKProgressionFormulas.h"
#include "UKGameEventsSubsystem.h"
#include "UKEquipmentSubsystem.h"
#include "UKGameInstance.h"
#include "UKLocationPortal.h"
#include "Camera/CameraComponent.h"
#include "EngineUtils.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UncleKirill.h"

AUKCharacter::AUKCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = JumpForce;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 315.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->GravityScale = CustomGravityScale;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.f;          // ~3 m — комфортно в комнатах
	CameraBoom->SocketOffset = FVector(0.f, 0.f, 75.f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = true;          // камера не проходит сквозь стены/потолок
	CameraBoom->ProbeSize = 14.f;                 // радиус проверки — держит персонажа в кадре
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 12.f;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->SetRelativeLocation(FVector(0.f, 0.f, -10.f));

	Abilities = CreateDefaultSubobject<UUKPlayerAbilities>(TEXT("Abilities"));

	// --- Временное видимое тело из примитивов (заменится MetaHuman-моделью Кирилла) ---
	// Все части крепятся к капсуле (scale 1), чтобы масштабы не искажались. Капсула = 96 uu полу-высота.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	UStaticMesh* Cyl = CylinderMesh.Succeeded() ? CylinderMesh.Object : nullptr;
	UStaticMesh* Sph = SphereMesh.Succeeded() ? SphereMesh.Object : nullptr;

	auto MakePart = [&](const TCHAR* Name, UStaticMesh* InMesh, FVector Scale, FVector Loc) -> UStaticMeshComponent*
	{
		UStaticMeshComponent* C = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		C->SetupAttachment(RootComponent);
		if (InMesh) C->SetStaticMesh(InMesh);
		C->SetRelativeScale3D(Scale);
		C->SetRelativeLocation(Loc);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		C->SetCastShadow(true);
		return C;
	};

	// Поджарое сложение: ноги, торс-кожанка, плечи, руки, шея, голова, волосы до плеч.
	LegLMesh      = MakePart(TEXT("LegL"),  Cyl, FVector(0.20f, 0.20f, 0.92f), FVector(0.f, -13.f, -50.f));
	LegRMesh      = MakePart(TEXT("LegR"),  Cyl, FVector(0.20f, 0.20f, 0.92f), FVector(0.f,  13.f, -50.f));
	BodyMesh      = MakePart(TEXT("BodyMesh"), Cyl, FVector(0.58f, 0.40f, 0.64f), FVector(0.f, 0.f, 18.f));
	ShouldersMesh = MakePart(TEXT("Shoulders"), Cyl, FVector(0.74f, 0.44f, 0.13f), FVector(0.f, 0.f, 50.f));
	ArmLMesh      = MakePart(TEXT("ArmL"),  Cyl, FVector(0.15f, 0.15f, 0.60f), FVector(0.f, -40.f, 14.f));
	ArmRMesh      = MakePart(TEXT("ArmR"),  Cyl, FVector(0.15f, 0.15f, 0.60f), FVector(0.f,  40.f, 14.f));
	NeckMesh      = MakePart(TEXT("Neck"),  Cyl, FVector(0.14f, 0.14f, 0.16f), FVector(2.f, 0.f, 60.f));
	HeadMesh      = MakePart(TEXT("HeadMesh"), Sph, FVector(0.26f, 0.26f, 0.29f), FVector(3.f, 0.f, 73.f));
	HairMesh      = MakePart(TEXT("HairMesh"), Sph, FVector(0.31f, 0.31f, 0.35f), FVector(-4.f, 0.f, 76.f));
}

void AUKCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UUKGameInstance* GI = Cast<UUKGameInstance>(GetGameInstance()))
	{
		BindStats(GI->GetOrCreateCharacterStats());
	}

	if (UUKGameEventsSubsystem* Events = UUKGameEventsSubsystem::Get(this))
	{
		Events->OnPlayerDied.AddDynamic(this, &AUKCharacter::HandlePlayerDiedEvent);
	}

	// Красим временное тело под облик Кирилла.
	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		auto Paint = [&](UStaticMeshComponent* C, const FLinearColor& Color)
		{
			if (!C) return;
			UMaterialInstanceDynamic* M = UMaterialInstanceDynamic::Create(Base, this);
			M->SetVectorParameterValue(TEXT("Color"), Color);
			C->SetMaterial(0, M);
		};
		const FLinearColor Jacket(0.05f, 0.05f, 0.06f);
		const FLinearColor Pants(0.04f, 0.04f, 0.05f);
		const FLinearColor Skin(0.82f, 0.66f, 0.58f);
		Paint(BodyMesh, Jacket);       // чёрная кожанка
		Paint(ShouldersMesh, Jacket);
		Paint(ArmLMesh, Jacket);
		Paint(ArmRMesh, Jacket);
		Paint(LegLMesh, Pants);        // чёрные штаны
		Paint(LegRMesh, Pants);
		Paint(NeckMesh, Skin);
		Paint(HeadMesh, Skin);         // бледная кожа
		Paint(HairMesh, FLinearColor(0.26f, 0.17f, 0.10f)); // русые волосы
	}

	ApplyCharacterVisual();
	ApplyCombatMovement();
}

void AUKCharacter::ApplyCharacterVisual()
{
	// Если назначена MetaHuman-модель — используем её и прячем примитив-заглушку.
	if (!KirillSkeletalMesh.IsNull())
	{
		if (USkeletalMesh* Sk = KirillSkeletalMesh.LoadSynchronous())
		{
			GetMesh()->SetSkeletalMeshAsset(Sk);
			GetMesh()->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -96.f), FRotator(0.f, -90.f, 0.f));
			if (!KirillAnimClass.IsNull())
			{
				if (UClass* AnimClass = KirillAnimClass.LoadSynchronous())
				{
					GetMesh()->SetAnimInstanceClass(AnimClass);
				}
			}
			const TArray<TObjectPtr<UStaticMeshComponent>> Parts = { BodyMesh, ShouldersMesh, ArmLMesh, ArmRMesh, NeckMesh, HeadMesh, HairMesh, LegLMesh, LegRMesh };
			for (UStaticMeshComponent* P : Parts)
			{
				if (P) P->SetVisibility(false);
			}
			UE_LOG(LogUncleKirill, Log, TEXT("Kirill MetaHuman mesh applied"));
			return;
		}
	}
	UE_LOG(LogUncleKirill, Log, TEXT("Kirill: using primitive placeholder body"));
}

void AUKCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	ApplyCombatMovement();
}

void AUKCharacter::BindStats(UUKCharacterStats* InStats)
{
	Stats = InStats;
	if (Abilities)
	{
		Abilities->BindStats(Stats);
	}
	ApplyCombatMovement();
}

void AUKCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bPaused) return;

	AttackCooldownLeft = FMath::Max(0.f, AttackCooldownLeft - DeltaSeconds);

	if (Abilities && Abilities->IsDashing())
	{
		return;
	}

	if (bKneeling)
	{
		return;
	}

	ApplyCombatMovement();

	const FUKCombatStats CS = Stats ? Stats->GetCombat() : UUKProgressionFormulas::GetCombatStats(10, 10, 10, 10, 10, 1);
	const float SpeedCm = CS.MoveSpeed * 100.f * (bWantsRun ? CS.RunMult : 1.f);
	GetCharacterMovement()->MaxWalkSpeed = SpeedCm;

	if (!MoveAxis.IsNearlyZero())
	{
		const FVector Fwd = GetCameraFlatForward();
		const FVector Right = GetCameraFlatRight();
		FVector Dir = (Fwd * MoveAxis.Y + Right * MoveAxis.X).GetSafeNormal2D();
		AddMovementInput(Dir, 1.f);

		const float Turn = bWantsRun ? 20.f : 14.f;
		const FRotator Want = Dir.Rotation();
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), Want, DeltaSeconds, Turn));
	}
}

void AUKCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	// Биндинги — в AUKPlayerController (Enhanced Input).
}

void AUKCharacter::ApplyCombatMovement()
{
	if (!Stats) return;
	const FUKCombatStats CS = Stats->GetCombat();
	GetCharacterMovement()->MaxWalkSpeed = CS.MoveSpeed * 100.f;
	GetCharacterMovement()->JumpZVelocity = JumpForce;
	GetCharacterMovement()->GravityScale = CustomGravityScale;
}

FVector AUKCharacter::GetCameraFlatForward() const
{
	if (AController* C = GetController())
	{
		FVector F = FRotator(0.f, C->GetControlRotation().Yaw, 0.f).Vector();
		return F.GetSafeNormal2D();
	}
	return GetActorForwardVector().GetSafeNormal2D();
}

FVector AUKCharacter::GetCameraFlatRight() const
{
	return FVector::CrossProduct(FVector::UpVector, GetCameraFlatForward()).GetSafeNormal();
}

void AUKCharacter::FaceCameraFlat(float TurnSpeed)
{
	const FVector Aim = GetCameraFlatForward();
	if (Aim.IsNearlyZero()) return;
	const FRotator Want = Aim.Rotation();
	if (TurnSpeed >= 500.f)
	{
		SetActorRotation(Want);
	}
	else
	{
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), Want, GetWorld()->GetDeltaSeconds(), TurnSpeed));
	}
}

void AUKCharacter::SetPaused(bool bInPaused)
{
	bPaused = bInPaused;
	MoveAxis = FVector2D::ZeroVector;
	bWantsRun = false;
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		if (bPaused)
		{
			Move->StopMovementImmediately();
		}
	}
}

void AUKCharacter::SetKneeling(bool bInKneeling)
{
	bKneeling = bInKneeling;
	SetActorScale3D(bKneeling ? FVector(1.f, 1.f, 0.92f) : FVector::OneVector);
}

void AUKCharacter::TeleportToLocation(FVector Pos)
{
	GetCharacterMovement()->StopMovementImmediately();
	SetActorLocation(Pos, false, nullptr, ETeleportType::TeleportPhysics);
}

void AUKCharacter::HandleMove(const FVector2D& Axis)
{
	MoveAxis = Axis;
}

void AUKCharacter::HandleLook(const FVector2D& Axis)
{
	if (bPaused) return;
	// Unity rotationSpeed ~2.5 на Mouse X/Y; Enhanced Input даёт дельту — масштаб подбираем.
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AUKCharacter::HandleJumpStarted()
{
	if (bPaused || bKneeling) return;
	if (Abilities && Abilities->IsDashing()) return;
	Jump();
}

void AUKCharacter::HandleRun(bool bPressed)
{
	bWantsRun = bPressed;
}

void AUKCharacter::HandleAttack()
{
	PerformAttack();
}

void AUKCharacter::PerformAttack()
{
	if (bPaused || bKneeling || !Stats) return;
	if (Abilities && Abilities->IsDashing()) return;
	if (AttackCooldownLeft > 0.f) return;

	FaceCameraFlat(999.f);

	const FUKCombatStats CS = Stats->GetCombat();
	AttackCooldownLeft = FMath::Max(CS.AttackCooldown, 0.35f);

	// Hitframe ~0.12 с как в Unity без HumanoidAnimDriver
	GetWorldTimerManager().ClearTimer(AttackHitTimer);
	GetWorldTimerManager().SetTimer(AttackHitTimer, this, &AUKCharacter::DealAttackDamage, 0.12f, false);
}

void AUKCharacter::DealAttackDamage()
{
	if (!Stats) return;
	FaceCameraFlat(999.f);

	const FUKCombatStats CS = Stats->GetCombat();
	bool bCrit = false;
	int32 Damage = UUKProgressionFormulas::RollAttack(CS, bCrit);
	if (UUKEquipmentSubsystem* Eq = UUKEquipmentSubsystem::Get(this))
	{
		Damage = Eq->ModifyDamage(Damage);
		if (!bCrit && FMath::FRand() < Eq->ExtraCritChance())
		{
			bCrit = true;
			Damage = FMath::RoundToInt(Damage * 1.5f);
		}
	}
	// Целей пока нет — урон посчитан для будущего hit-scan / overlap.
	UE_LOG(LogUncleKirill, Verbose, TEXT("Attack swing dmg=%d crit=%d"), Damage, bCrit ? 1 : 0);
}

void AUKCharacter::HandleInteract()
{
	if (bPaused) return;

	UWorld* World = GetWorld();
	if (!World) return;

	AUKLocationPortal* Best = nullptr;
	float BestDistSq = FMath::Square(220.f);
	const FVector MyLoc = GetActorLocation();
	for (TActorIterator<AUKLocationPortal> It(World); It; ++It)
	{
		const float DistSq = FVector::DistSquared(It->GetActorLocation(), MyLoc);
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Best = *It;
		}
	}
	if (Best && Best->TryInteract(this))
	{
		return;
	}

	UE_LOG(LogUncleKirill, Verbose, TEXT("Interact: nothing nearby"));
}

void AUKCharacter::HandleKneel()
{
	// hold обрабатывается через HandleKneelHeld
}

void AUKCharacter::HandleKneelHeld(bool bHeld)
{
	if (bPaused) return;
	SetKneeling(bHeld);
}

void AUKCharacter::HandleDash()
{
	if (bPaused || bKneeling || !Abilities) return;
	Abilities->TryDash(bWantsRun, MoveAxis);
}

void AUKCharacter::HandleHeal()
{
	if (bPaused || !Abilities) return;
	Abilities->TryHeal();
}

void AUKCharacter::HandleWave()
{
	if (bPaused || !Abilities) return;
	Abilities->TrySkillWave();
}

void AUKCharacter::HandleBarrier()
{
	if (bPaused || !Abilities) return;
	Abilities->TryBarrier();
}

void AUKCharacter::HandleDance()
{
	if (bPaused || bKneeling) return;
	UE_LOG(LogUncleKirill, Log, TEXT("Dance (anim hook)"));
}

void AUKCharacter::HandlePlayerDiedEvent()
{
	OnPlayerDied();
}

void AUKCharacter::OnPlayerDied()
{
	UE_LOG(LogUncleKirill, Warning, TEXT("Player died"));
	SetPaused(true);
}
