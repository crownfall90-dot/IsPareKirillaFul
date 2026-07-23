// Copyright Uncle Kirill.
// Порт Gameplay/PlayerController.cs → ACharacter.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UKCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class USkeletalMesh;
class UAnimInstance;
class UUKCharacterStats;
class UUKPlayerAbilities;

UCLASS()
class UNCLEKIRILL_API AUKCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AUKCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** Временное видимое тело из примитивов (до MetaHuman-модели Кирилла). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> BodyMesh;   // торс / чёрная кожанка

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> HeadMesh;   // голова / бледная кожа

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> HairMesh;   // русые волосы до плеч

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> LegLMesh;   // левая нога / чёрные штаны

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> LegRMesh;   // правая нога

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> NeckMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> ShouldersMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> ArmLMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Body")
	TObjectPtr<UStaticMeshComponent> ArmRMesh;

	/**
	 * Готовая модель Кирилла (MetaHuman). Назначь сюда скелетный меш —
	 * примитив-заглушка автоматически скроется. См. Docs/Kirill_Character_Brief.md.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Kirill")
	TSoftObjectPtr<USkeletalMesh> KirillSkeletalMesh;

	/** Anim Blueprint для модели Кирилла (idle/walk/run/jump). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Kirill")
	TSoftClassPtr<UAnimInstance> KirillAnimClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Abilities")
	TObjectPtr<UUKPlayerAbilities> Abilities;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	TObjectPtr<UUKCharacterStats> Stats;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float JumpForce = 900.f;

	/** Аналог Unity gravity scale на CharacterController (−28 → ~2800 uu/s²). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float CustomGravityScale = 2.8f;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Player")
	void SetPaused(bool bInPaused);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Player")
	void SetKneeling(bool bInKneeling);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Player")
	void TeleportToLocation(FVector Pos);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Player")
	void PerformAttack();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Player")
	void BindStats(UUKCharacterStats* InStats);

	/** Горизонталь взгляда камеры (yaw boom). */
	UFUNCTION(BlueprintPure, Category = "UncleKirill|Player")
	FVector GetCameraFlatForward() const;

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Player")
	FVector GetCameraFlatRight() const;

	bool IsGameplayPaused() const { return bPaused; }
	bool IsKneeling() const { return bKneeling; }

	// Вызовы из PlayerController (Enhanced Input)
	void HandleMove(const FVector2D& Axis);
	void HandleLook(const FVector2D& Axis);
	void HandleJumpStarted();
	void HandleRun(bool bPressed);
	void HandleAttack();
	void HandleInteract();
	void HandleKneel();
	void HandleKneelHeld(bool bHeld);
	void HandleDash();
	void HandleHeal();
	void HandleWave();
	void HandleBarrier();
	void HandleDance();

protected:
	/** Ставит MetaHuman-меш (если назначен) или показывает примитив-заглушку. */
	void ApplyCharacterVisual();
	void ApplyCombatMovement();
	void FaceCameraFlat(float TurnSpeed);
	void DealAttackDamage();
	void OnPlayerDied();

	UFUNCTION()
	void HandlePlayerDiedEvent();

	FVector2D MoveAxis = FVector2D::ZeroVector;
	bool bWantsRun = false;
	bool bPaused = false;
	bool bKneeling = false;
	float AttackCooldownLeft = 0.f;
	FTimerHandle AttackHitTimer;
};
