// Copyright Uncle Kirill.
// Порт PlayerController + InputBindings → Enhanced Input (IMC создаётся в рантайме).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UKPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class AUKCharacter;
struct FInputActionValue;

UCLASS()
class UNCLEKIRILL_API AUKPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AUKPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;

protected:
	void EnsureDefaultInputAssets();
	void BindEnhancedInput();

	void OnMove(const FInputActionValue& Value);
	void OnMoveCompleted(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnJumpStarted(const FInputActionValue& Value);
	void OnJumpCompleted(const FInputActionValue& Value);
	void OnRunStarted(const FInputActionValue& Value);
	void OnRunCompleted(const FInputActionValue& Value);
	void OnAttack(const FInputActionValue& Value);
	void OnInteract(const FInputActionValue& Value);
	void OnKneelStarted(const FInputActionValue& Value);
	void OnKneelCompleted(const FInputActionValue& Value);
	void OnDash(const FInputActionValue& Value);
	void OnHeal(const FInputActionValue& Value);
	void OnWave(const FInputActionValue& Value);
	void OnBarrier(const FInputActionValue& Value);
	void OnDance(const FInputActionValue& Value);
	void OnPause(const FInputActionValue& Value);

	UPROPERTY() TObjectPtr<UInputMappingContext> DefaultMapping;
	UPROPERTY() TObjectPtr<UInputAction> MoveAction;
	UPROPERTY() TObjectPtr<UInputAction> LookAction;
	UPROPERTY() TObjectPtr<UInputAction> JumpAction;
	UPROPERTY() TObjectPtr<UInputAction> RunAction;
	UPROPERTY() TObjectPtr<UInputAction> AttackAction;
	UPROPERTY() TObjectPtr<UInputAction> InteractAction;
	UPROPERTY() TObjectPtr<UInputAction> KneelAction;
	UPROPERTY() TObjectPtr<UInputAction> DashAction;
	UPROPERTY() TObjectPtr<UInputAction> HealAction;
	UPROPERTY() TObjectPtr<UInputAction> WaveAction;
	UPROPERTY() TObjectPtr<UInputAction> BarrierAction;
	UPROPERTY() TObjectPtr<UInputAction> DanceAction;
	UPROPERTY() TObjectPtr<UInputAction> PauseAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	int32 MappingPriority = 0;

	TWeakObjectPtr<AUKCharacter> UKCharacter;
};
