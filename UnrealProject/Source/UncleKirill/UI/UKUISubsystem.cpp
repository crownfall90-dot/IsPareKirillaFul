// Copyright IsPareKirillaFul.
#include "UKUISubsystem.h"
#include "UKMainMenuWidget.h"
#include "UKLoadingScreenWidget.h"
#include "UKRuntimeHudWidget.h"
#include "UKCharacter.h"
#include "UKGameInstance.h"
#include "UKLocationSubsystem.h"
#include "UKGameEventsSubsystem.h"
#include "UKAudioSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "TimerManager.h"
#include "UncleKirill.h"

void UUKUISubsystem::ShowHudMessage(const FString& Message)
{
	LastHudMessage = Message;
	OnHudMessage.Broadcast(Message);
}

void UUKUISubsystem::ShowObjective(const FString& Text)
{
	LastObjective = Text;
	OnObjectiveText.Broadcast(Text);
}

UUKUISubsystem* UUKUISubsystem::Get(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return nullptr;
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!World) return nullptr;
	const UGameInstance* GI = World->GetGameInstance();
	return GI ? GI->GetSubsystem<UUKUISubsystem>() : nullptr;
}

APlayerController* UUKUISubsystem::GetLocalPC() const
{
	UWorld* World = GetWorld();
	return World ? UGameplayStatics::GetPlayerController(World, 0) : nullptr;
}

void UUKUISubsystem::CenterMouse(APlayerController* PC) const
{
	if (!PC) return;
	int32 SizeX = 0, SizeY = 0;
	PC->GetViewportSize(SizeX, SizeY);
	if (SizeX > 0 && SizeY > 0)
	{
		PC->SetMouseLocation(SizeX / 2, SizeY / 2);
	}
}

void UUKUISubsystem::SetPlayerGameplayPaused(bool bPaused)
{
	if (UWorld* World = GetWorld())
	{
		if (AUKCharacter* Char = Cast<AUKCharacter>(UGameplayStatics::GetPlayerPawn(World, 0)))
		{
			Char->SetPaused(bPaused);
		}
	}
}

void UUKUISubsystem::SyncInputMode()
{
	APlayerController* PC = GetLocalPC();
	if (!PC) return;

	PC->FlushPressedKeys();

	UUserWidget* FocusWidget = nullptr;
	bool bUiOverlay = false;
	bool bShowCursor = false;

	const bool bLoading = LoadingScreenWidget != nullptr;
	if (bLoading)
	{
		bUiOverlay = true;
		bShowCursor = false;
		FocusWidget = LoadingScreenWidget;
	}
	else if (MainMenuWidget)
	{
		bUiOverlay = true;
		bShowCursor = true;
		FocusWidget = MainMenuWidget;
	}
	else if (PauseMenuWidget)
	{
		bUiOverlay = true;
		bShowCursor = true;
		FocusWidget = PauseMenuWidget;
	}

	if (bUiOverlay)
	{
		FInputModeUIOnly Mode;
		if (FocusWidget)
		{
			Mode.SetWidgetToFocus(FocusWidget->TakeWidget());
		}
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = bShowCursor;
		// Loading и вход в игру не паузим — иначе мировые таймеры boot/enter зависают.
		PC->SetPause(!bLoading && !bEnterRunning);
		PC->SetIgnoreMoveInput(true);
		PC->SetIgnoreLookInput(true);
		SetPlayerGameplayPaused(true);

		if (bShowCursor)
		{
			CenterMouse(PC);
		}
	}
	else
	{
		FInputModeGameOnly Mode;
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = false;
		PC->SetPause(false);
		PC->ResetIgnoreMoveInput();
		PC->ResetIgnoreLookInput();
		SetPlayerGameplayPaused(false);
	}
}

bool UUKUISubsystem::IsMainMenuOpen() const
{
	return MainMenuWidget != nullptr;
}

void UUKUISubsystem::ShowMainMenu()
{
	UWorld* World = GetWorld();
	if (!World) return;

	// Снимаем оверлеи без промежуточного Sync (иначе мигает GameOnly и пропадает курсор).
	if (LoadingScreenWidget)
	{
		UUKLoadingScreenWidget* Closing = LoadingScreenWidget;
		LoadingScreenWidget = nullptr;
		Closing->RemoveFromParent();
	}
	if (GameplayHudWidget)
	{
		UUKRuntimeHudWidget* Closing = GameplayHudWidget;
		GameplayHudWidget = nullptr;
		Closing->RemoveFromParent();
	}
	if (PauseMenuWidget)
	{
		UUKPauseMenuWidget* Closing = PauseMenuWidget;
		PauseMenuWidget = nullptr;
		Closing->RemoveFromParent();
	}

	if (!MainMenuWidget)
	{
		if (APlayerController* PC = GetLocalPC())
		{
			MainMenuWidget = CreateWidget<UUKMainMenuWidget>(PC, UUKMainMenuWidget::StaticClass());
		}
		else if (UGameInstance* GI = GetGameInstance())
		{
			MainMenuWidget = CreateWidget<UUKMainMenuWidget>(GI, UUKMainMenuWidget::StaticClass());
		}
	}

	if (MainMenuWidget)
	{
		if (!MainMenuWidget->IsInViewport())
		{
			MainMenuWidget->AddToViewport(100);
		}
		MainMenuWidget->RefreshContinueVisibility();
		MainMenuWidget->ResetSettingsPanel();
		if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
		{
			Audio->StopGameplayMusic();
		}
		bEnterRunning = false;
		if (MainMenuWidget)
		{
			MainMenuWidget->SetVisibility(ESlateVisibility::Visible);
		}
		SyncInputMode();
		UE_LOG(LogUncleKirill, Log, TEXT("Main menu shown"));
	}
	else
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Failed to create MainMenuWidget"));
	}
}

void UUKUISubsystem::HideMainMenu()
{
	if (!MainMenuWidget) return;

	UUKMainMenuWidget* Closing = MainMenuWidget;
	MainMenuWidget = nullptr;
	Closing->RemoveFromParent();
	SyncInputMode();
	UE_LOG(LogUncleKirill, Log, TEXT("Main menu hidden"));
}

void UUKUISubsystem::ShowLoadingScreen(const FString& StatusText)
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (!LoadingScreenWidget)
	{
		if (APlayerController* PC = GetLocalPC())
		{
			LoadingScreenWidget = CreateWidget<UUKLoadingScreenWidget>(PC, UUKLoadingScreenWidget::StaticClass());
		}
		else if (UGameInstance* GI = GetGameInstance())
		{
			LoadingScreenWidget = CreateWidget<UUKLoadingScreenWidget>(GI, UUKLoadingScreenWidget::StaticClass());
		}
	}

	if (LoadingScreenWidget)
	{
		LoadingScreenWidget->SetStatusText(StatusText);
		if (!LoadingScreenWidget->IsInViewport())
		{
			LoadingScreenWidget->AddToViewport(120);
		}
		LoadingScreenWidget->SetFadeTarget(1.f, 0.55f);
		SyncInputMode();
	}
}

void UUKUISubsystem::HideLoadingScreen()
{
	if (!LoadingScreenWidget) return;

	UUKLoadingScreenWidget* Closing = LoadingScreenWidget;
	LoadingScreenWidget = nullptr;
	Closing->RemoveFromParent();
	SyncInputMode();
}

void UUKUISubsystem::SetLoadingProgress(float Progress01, const FString& Status, const FString& Tip)
{
	if (!LoadingScreenWidget)
	{
		ShowLoadingScreen(Status);
	}
	if (LoadingScreenWidget)
	{
		LoadingScreenWidget->SetProgress(Progress01);
		LoadingScreenWidget->SetStatusText(Status);
		if (!Tip.IsEmpty())
		{
			LoadingScreenWidget->SetTip(Tip);
		}
	}
}

void UUKUISubsystem::CameraFadeToBlack(float Duration)
{
	if (APlayerController* PC = GetLocalPC())
	{
		if (PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StartCameraFade(0.f, 1.f, Duration, FLinearColor::Black, false, true);
		}
	}
}

void UUKUISubsystem::CameraFadeFromBlack(float Duration)
{
	if (APlayerController* PC = GetLocalPC())
	{
		if (PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StartCameraFade(1.f, 0.f, Duration, FLinearColor::Black, false, false);
		}
	}
}

void UUKUISubsystem::ScheduleBootStep(float DelaySec)
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().ClearTimer(BootTimer);
	World->GetTimerManager().SetTimer(
		BootTimer,
		FTimerDelegate::CreateUObject(this, &UUKUISubsystem::RunBootStep),
		DelaySec,
		false);
}

void UUKUISubsystem::StartBootFlow()
{
	if (bBootRunning) return;
	bBootRunning = true;
	BootStepIndex = 0;

	CameraFadeToBlack(0.05f);
	ShowLoadingScreen(TEXT("Запуск..."));
	SetLoadingProgress(0.02f, TEXT("Запуск..."), TEXT("Добро пожаловать"));
	if (LoadingScreenWidget)
	{
		LoadingScreenWidget->SetRenderOpacity(0.f);
		LoadingScreenWidget->SetFadeTarget(1.f, 0.7f);
	}
	ScheduleBootStep(0.35f);
}

void UUKUISubsystem::RunBootStep()
{
	switch (BootStepIndex)
	{
	case 0:
		SetLoadingProgress(0.18f, TEXT("Инициализация мира..."), TEXT("Готовим сцену"));
		ScheduleBootStep(0.45f);
		break;
	case 1:
		SetLoadingProgress(0.38f, TEXT("Сборка квартиры..."), TEXT("Коммуналка Кирилла"));
		if (UUKLocationSubsystem* Loc = UUKLocationSubsystem::Get(this))
		{
			Loc->EnsureStarterLocations();
		}
		ScheduleBootStep(0.55f);
		break;
	case 2:
		SetLoadingProgress(0.58f, TEXT("Системы персонажа..."), TEXT("Статы · инвентарь · сейв"));
		ScheduleBootStep(0.4f);
		break;
	case 3:
		SetLoadingProgress(0.78f, TEXT("Интерфейс..."), TEXT("Меню · HUD · управление"));
		ScheduleBootStep(0.4f);
		break;
	case 4:
		SetLoadingProgress(0.94f, TEXT("Почти готово..."), TEXT("Ещё мгновение"));
		ScheduleBootStep(0.45f);
		break;
	case 5:
		SetLoadingProgress(1.f, TEXT("Готово"), TEXT(""));
		if (LoadingScreenWidget)
		{
			LoadingScreenWidget->SetFadeTarget(0.f, 0.65f);
		}
		ScheduleBootStep(0.75f);
		break;
	case 6:
		HideLoadingScreen();
		ShowMainMenu();
		CameraFadeFromBlack(1.1f);
		bBootRunning = false;
		break;
	default:
		bBootRunning = false;
		break;
	}
	++BootStepIndex;
}

void UUKUISubsystem::ScheduleEnterStep(float DelaySec)
{
	UWorld* World = GetWorld();
	if (!World) return;
	// На паузе меню таймеры молчат — enter всегда снят с pause в BeginEnterGameplay.
	World->GetTimerManager().ClearTimer(EnterTimer);
	World->GetTimerManager().SetTimer(
		EnterTimer,
		FTimerDelegate::CreateUObject(this, &UUKUISubsystem::RunEnterStep),
		DelaySec,
		false);
}

void UUKUISubsystem::BeginEnterGameplay(bool bContinueSave)
{
	if (bEnterRunning) return;
	bEnterRunning = true;
	bEnterContinueSave = bContinueSave;
	EnterStepIndex = 0;

	UE_LOG(LogUncleKirill, Log, TEXT("BeginEnterGameplay continue=%d"), bContinueSave ? 1 : 0);

	// Меню держит SetPause(true) — без снятия паузы fade/таймеры не идут, кнопка «мертвая».
	if (MainMenuWidget)
	{
		MainMenuWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
		MainMenuWidget->SetRenderOpacity(1.f);
	}
	if (APlayerController* PC = GetLocalPC())
	{
		PC->SetPause(false);
		PC->SetIgnoreMoveInput(true);
		PC->SetIgnoreLookInput(true);
	}

	CameraFadeToBlack(0.55f);
	ScheduleEnterStep(0.55f);
}

void UUKUISubsystem::RunEnterStep()
{
	switch (EnterStepIndex)
	{
	case 0:
		HideMainMenu();
		ShowLoadingScreen(TEXT("Вход в игру..."));
		SetLoadingProgress(0.1f, TEXT("Вход в игру..."), TEXT("Загружаем сессию"));
		if (LoadingScreenWidget)
		{
			LoadingScreenWidget->SetRenderOpacity(0.f);
			LoadingScreenWidget->SetFadeTarget(1.f, 0.35f);
		}
		ScheduleEnterStep(0.4f);
		break;
	case 1:
		SetLoadingProgress(0.4f, TEXT("Состояние персонажа..."), TEXT(""));
		if (UUKGameInstance* GI = Cast<UUKGameInstance>(GetGameInstance()))
		{
			if (bEnterContinueSave)
			{
				if (!GI->LoadPersisted())
				{
					GI->StartNewGame();
				}
			}
			else
			{
				GI->StartNewGame();
			}
		}
		ScheduleEnterStep(0.35f);
		break;
	case 2:
		SetLoadingProgress(0.7f, TEXT("Телепорт в коммуналку..."), TEXT(""));
		if (UUKLocationSubsystem* Loc = UUKLocationSubsystem::Get(this))
		{
			Loc->TravelTo(EUKLocationId::Apartment);
		}
		ScheduleEnterStep(0.4f);
		break;
	case 3:
		SetLoadingProgress(0.92f, TEXT("Финальная подготовка..."), TEXT(""));
		ShowGameplayHud();
		ScheduleEnterStep(0.35f);
		break;
	case 4:
		SetLoadingProgress(1.f, TEXT("Поехали"), TEXT(""));
		if (LoadingScreenWidget)
		{
			LoadingScreenWidget->SetFadeTarget(0.f, 0.5f);
		}
		ScheduleEnterStep(0.55f);
		break;
	case 5:
		HideLoadingScreen();
		CameraFadeFromBlack(1.25f);
		SyncInputMode();
		if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
		{
			Audio->StartGameplayMusic();
		}
		ShowObjective(TEXT("Коммуналка · дверь в коридоре — выход в город"));
		ShowHudMessage(TEXT("E у двери — Линия / Квартирник / Европа"));
		bEnterRunning = false;
		break;
	default:
		bEnterRunning = false;
		break;
	}
	++EnterStepIndex;
}

bool UUKUISubsystem::IsPauseMenuOpen() const
{
	return PauseMenuWidget != nullptr;
}

void UUKUISubsystem::ShowPauseMenu()
{
	UWorld* World = GetWorld();
	if (!World || PauseMenuWidget || MainMenuWidget || LoadingScreenWidget) return;

	if (APlayerController* PC = GetLocalPC())
	{
		PauseMenuWidget = CreateWidget<UUKPauseMenuWidget>(PC, UUKPauseMenuWidget::StaticClass());
	}
	if (PauseMenuWidget)
	{
		PauseMenuWidget->AddToViewport(90);
		SyncInputMode();
		UE_LOG(LogUncleKirill, Log, TEXT("Pause menu shown"));
	}
}

void UUKUISubsystem::HidePauseMenu()
{
	if (!PauseMenuWidget) return;

	UUKPauseMenuWidget* Closing = PauseMenuWidget;
	PauseMenuWidget = nullptr;
	Closing->RemoveFromParent();
	SyncInputMode();
	UE_LOG(LogUncleKirill, Log, TEXT("Pause menu hidden"));
}

void UUKUISubsystem::TogglePauseMenu()
{
	if (MainMenuWidget || LoadingScreenWidget) return;
	if (PauseMenuWidget) HidePauseMenu();
	else ShowPauseMenu();
}

void UUKUISubsystem::ShowGameplayHud()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (!GameplayHudWidget)
	{
		if (APlayerController* PC = GetLocalPC())
		{
			GameplayHudWidget = CreateWidget<UUKRuntimeHudWidget>(PC, UUKRuntimeHudWidget::StaticClass());
		}
	}
	if (GameplayHudWidget && !GameplayHudWidget->IsInViewport())
	{
		GameplayHudWidget->AddToViewport(20);
	}
}

void UUKUISubsystem::HideGameplayHud()
{
	if (!GameplayHudWidget) return;

	UUKRuntimeHudWidget* Closing = GameplayHudWidget;
	GameplayHudWidget = nullptr;
	Closing->RemoveFromParent();
}

void UUKHudWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->OnHudMessage.AddDynamic(this, &UUKHudWidget::HandleHudMessage);
	}
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(this))
	{
		E->OnHealthChanged.AddDynamic(this, &UUKHudWidget::HandleHealth);
		E->OnManaChanged.AddDynamic(this, &UUKHudWidget::HandleMana);
		E->OnMoneyChanged.AddDynamic(this, &UUKHudWidget::HandleMoney);
	}
}

void UUKHudWidget::NativeDestruct()
{
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->OnHudMessage.RemoveDynamic(this, &UUKHudWidget::HandleHudMessage);
	}
	if (UUKGameEventsSubsystem* E = UUKGameEventsSubsystem::Get(this))
	{
		E->OnHealthChanged.RemoveDynamic(this, &UUKHudWidget::HandleHealth);
		E->OnManaChanged.RemoveDynamic(this, &UUKHudWidget::HandleMana);
		E->OnMoneyChanged.RemoveDynamic(this, &UUKHudWidget::HandleMoney);
	}
	Super::NativeDestruct();
}

void UUKHudWidget::OnHudMessageReceived_Implementation(const FString& /*Message*/) {}
void UUKHudWidget::OnVitalsChanged_Implementation(int32 /*HP*/, int32 /*MaxHP*/, int32 /*MP*/, int32 /*MaxMP*/) {}
void UUKHudWidget::OnMoneyChangedUI_Implementation(int32 /*Money*/) {}

void UUKHudWidget::HandleHudMessage(const FString& Message) { OnHudMessageReceived(Message); }

void UUKHudWidget::HandleHealth(int32 Current, int32 Max)
{
	CachedHP = Current;
	CachedMaxHP = Max;
	OnVitalsChanged(CachedHP, CachedMaxHP, CachedMP, CachedMaxMP);
}

void UUKHudWidget::HandleMana(int32 Current, int32 Max)
{
	CachedMP = Current;
	CachedMaxMP = Max;
	OnVitalsChanged(CachedHP, CachedMaxHP, CachedMP, CachedMaxMP);
}

void UUKHudWidget::HandleMoney(int32 Money)
{
	OnMoneyChangedUI(Money);
}
