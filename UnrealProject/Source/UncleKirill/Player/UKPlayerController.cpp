// Copyright Uncle Kirill.
#include "UKPlayerController.h"
#include "UKCharacter.h"
#include "UKUISubsystem.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Engine/LocalPlayer.h"
#include "UncleKirill.h"

AUKPlayerController::AUKPlayerController()
{
	bShowMouseCursor = false;
}

void AUKPlayerController::BeginPlay()
{
	Super::BeginPlay();
	EnsureDefaultInputAssets();

	if (ULocalPlayer* LP = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (DefaultMapping)
			{
				Subsystem->AddMappingContext(DefaultMapping, MappingPriority);
			}
		}
	}

	FInputModeGameOnly Mode;
	SetInputMode(Mode);
	bShowMouseCursor = false;

	if (PlayerCameraManager)
	{
		// ThirdPersonCamera: minPitch -20, maxPitch 50
		PlayerCameraManager->ViewPitchMin = -20.f;
		PlayerCameraManager->ViewPitchMax = 50.f;
	}
}

void AUKPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	UKCharacter = Cast<AUKCharacter>(InPawn);
}

void AUKPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	EnsureDefaultInputAssets();
	BindEnhancedInput();
}

void AUKPlayerController::EnsureDefaultInputAssets()
{
	if (DefaultMapping) return;

	auto MakeAction = [this](const TCHAR* Name, EInputActionValueType Type) -> UInputAction*
	{
		UInputAction* Action = NewObject<UInputAction>(this, Name);
		Action->ValueType = Type;
		return Action;
	};

	MoveAction = MakeAction(TEXT("IA_Move"), EInputActionValueType::Axis2D);
	LookAction = MakeAction(TEXT("IA_Look"), EInputActionValueType::Axis2D);
	JumpAction = MakeAction(TEXT("IA_Jump"), EInputActionValueType::Boolean);
	RunAction = MakeAction(TEXT("IA_Run"), EInputActionValueType::Boolean);
	AttackAction = MakeAction(TEXT("IA_Attack"), EInputActionValueType::Boolean);
	InteractAction = MakeAction(TEXT("IA_Interact"), EInputActionValueType::Boolean);
	KneelAction = MakeAction(TEXT("IA_Kneel"), EInputActionValueType::Boolean);
	DashAction = MakeAction(TEXT("IA_Dash"), EInputActionValueType::Boolean);
	HealAction = MakeAction(TEXT("IA_Heal"), EInputActionValueType::Boolean);
	WaveAction = MakeAction(TEXT("IA_Wave"), EInputActionValueType::Boolean);
	BarrierAction = MakeAction(TEXT("IA_Barrier"), EInputActionValueType::Boolean);
	DanceAction = MakeAction(TEXT("IA_Dance"), EInputActionValueType::Boolean);
	PauseAction = MakeAction(TEXT("IA_Pause"), EInputActionValueType::Boolean);

	DefaultMapping = NewObject<UInputMappingContext>(this, TEXT("IMC_Default"));

	// WASD → Move Axis2D (X = strafe, Y = forward) — как Unity Horizontal/Vertical
	{
		FEnhancedActionKeyMapping& W = DefaultMapping->MapKey(MoveAction, EKeys::W);
		UInputModifierSwizzleAxis* SwizzleW = NewObject<UInputModifierSwizzleAxis>(this);
		SwizzleW->Order = EInputAxisSwizzle::YXZ;
		W.Modifiers.Add(SwizzleW);

		FEnhancedActionKeyMapping& S = DefaultMapping->MapKey(MoveAction, EKeys::S);
		UInputModifierNegate* NegS = NewObject<UInputModifierNegate>(this);
		UInputModifierSwizzleAxis* SwizzleS = NewObject<UInputModifierSwizzleAxis>(this);
		SwizzleS->Order = EInputAxisSwizzle::YXZ;
		S.Modifiers.Add(NegS);
		S.Modifiers.Add(SwizzleS);

		DefaultMapping->MapKey(MoveAction, EKeys::D);

		FEnhancedActionKeyMapping& A = DefaultMapping->MapKey(MoveAction, EKeys::A);
		UInputModifierNegate* NegA = NewObject<UInputModifierNegate>(this);
		A.Modifiers.Add(NegA);
	}

	// Мышь look — чувствительность ~2.5 как в ThirdPersonCamera
	{
		FEnhancedActionKeyMapping& MX = DefaultMapping->MapKey(LookAction, EKeys::MouseX);
		UInputModifierScalar* ScaleX = NewObject<UInputModifierScalar>(this);
		ScaleX->Scalar = FVector(2.5f, 2.5f, 2.5f);
		MX.Modifiers.Add(ScaleX);

		FEnhancedActionKeyMapping& MY = DefaultMapping->MapKey(LookAction, EKeys::MouseY);
		UInputModifierScalar* ScaleY = NewObject<UInputModifierScalar>(this);
		ScaleY->Scalar = FVector(2.5f, 2.5f, 2.5f);
		UInputModifierNegate* NegY = NewObject<UInputModifierNegate>(this);
		UInputModifierSwizzleAxis* SwizzleY = NewObject<UInputModifierSwizzleAxis>(this);
		SwizzleY->Order = EInputAxisSwizzle::YXZ;
		MY.Modifiers.Add(ScaleY);
		MY.Modifiers.Add(NegY);
		MY.Modifiers.Add(SwizzleY);
	}

	// Дефолты 1:1 с InputBindings.cs
	DefaultMapping->MapKey(JumpAction, EKeys::SpaceBar);
	DefaultMapping->MapKey(RunAction, EKeys::LeftShift);
	DefaultMapping->MapKey(AttackAction, EKeys::LeftMouseButton);
	DefaultMapping->MapKey(InteractAction, EKeys::E);
	DefaultMapping->MapKey(KneelAction, EKeys::C);
	DefaultMapping->MapKey(DashAction, EKeys::LeftAlt);
	DefaultMapping->MapKey(HealAction, EKeys::One);
	DefaultMapping->MapKey(WaveAction, EKeys::Two);
	DefaultMapping->MapKey(BarrierAction, EKeys::Three);
	DefaultMapping->MapKey(DanceAction, EKeys::H);
	DefaultMapping->MapKey(PauseAction, EKeys::Escape);

	UE_LOG(LogUncleKirill, Log, TEXT("Enhanced Input IMC created (runtime defaults)"));
}

void AUKPlayerController::BindEnhancedInput()
{
	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EIC)
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("InputComponent is not EnhancedInputComponent — check DefaultInput.ini"));
		return;
	}

	EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUKPlayerController::OnMove);
	EIC->BindAction(MoveAction, ETriggerEvent::Completed, this, &AUKPlayerController::OnMoveCompleted);
	EIC->BindAction(MoveAction, ETriggerEvent::Canceled, this, &AUKPlayerController::OnMoveCompleted);
	EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUKPlayerController::OnLook);
	EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &AUKPlayerController::OnJumpStarted);
	EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &AUKPlayerController::OnJumpCompleted);
	EIC->BindAction(RunAction, ETriggerEvent::Started, this, &AUKPlayerController::OnRunStarted);
	EIC->BindAction(RunAction, ETriggerEvent::Completed, this, &AUKPlayerController::OnRunCompleted);
	EIC->BindAction(AttackAction, ETriggerEvent::Started, this, &AUKPlayerController::OnAttack);
	EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &AUKPlayerController::OnInteract);
	EIC->BindAction(KneelAction, ETriggerEvent::Started, this, &AUKPlayerController::OnKneelStarted);
	EIC->BindAction(KneelAction, ETriggerEvent::Completed, this, &AUKPlayerController::OnKneelCompleted);
	EIC->BindAction(DashAction, ETriggerEvent::Started, this, &AUKPlayerController::OnDash);
	EIC->BindAction(HealAction, ETriggerEvent::Started, this, &AUKPlayerController::OnHeal);
	EIC->BindAction(WaveAction, ETriggerEvent::Started, this, &AUKPlayerController::OnWave);
	EIC->BindAction(BarrierAction, ETriggerEvent::Started, this, &AUKPlayerController::OnBarrier);
	EIC->BindAction(DanceAction, ETriggerEvent::Started, this, &AUKPlayerController::OnDance);
	EIC->BindAction(PauseAction, ETriggerEvent::Started, this, &AUKPlayerController::OnPause);
}

void AUKPlayerController::OnMove(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleMove(Value.Get<FVector2D>());
}

void AUKPlayerController::OnMoveCompleted(const FInputActionValue& Value)
{
	// Клавиша отпущена — прекратить движение (иначе персонаж шёл бы вечно).
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleMove(FVector2D::ZeroVector);
}

void AUKPlayerController::OnLook(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleLook(Value.Get<FVector2D>());
}

void AUKPlayerController::OnJumpStarted(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleJumpStarted();
}

void AUKPlayerController::OnJumpCompleted(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->StopJumping();
}

void AUKPlayerController::OnRunStarted(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleRun(true);
}

void AUKPlayerController::OnRunCompleted(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleRun(false);
}

void AUKPlayerController::OnAttack(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleAttack();
}

void AUKPlayerController::OnInteract(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleInteract();
}

void AUKPlayerController::OnKneelStarted(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleKneelHeld(true);
}

void AUKPlayerController::OnKneelCompleted(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleKneelHeld(false);
}

void AUKPlayerController::OnDash(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleDash();
}

void AUKPlayerController::OnHeal(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleHeal();
}

void AUKPlayerController::OnWave(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleWave();
}

void AUKPlayerController::OnBarrier(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleBarrier();
}

void AUKPlayerController::OnDance(const FInputActionValue& Value)
{
	if (AUKCharacter* C = UKCharacter.Get()) C->HandleDance();
}

void AUKPlayerController::OnPause(const FInputActionValue& Value)
{
	// ESC → меню паузы (Продолжить / Настройки / Выход в главное меню).
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->TogglePauseMenu();
	}
}
