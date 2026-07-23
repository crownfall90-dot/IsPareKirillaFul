// Copyright Uncle Kirill.
// Порт UIManager / PlayerStatusHud → шина UI + базовый UUserWidget.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Blueprint/UserWidget.h"
#include "UKMainMenuWidget.h"
#include "UKLoadingScreenWidget.h"
#include "UKPauseMenuWidget.h"
#include "UKUISubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUKOnHudMessage, const FString&, Message);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUKOnObjectiveText, const FString&, Text);

UCLASS()
class UNCLEKIRILL_API UUKUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "UI") FUKOnHudMessage OnHudMessage;
	UPROPERTY(BlueprintAssignable, Category = "UI") FUKOnObjectiveText OnObjectiveText;

	UPROPERTY(BlueprintReadOnly, Category = "UI") FString LastHudMessage;
	UPROPERTY(BlueprintReadOnly, Category = "UI") FString LastObjective;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void ShowHudMessage(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void ShowObjective(const FString& Text);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|UI", meta = (WorldContext = "WorldContextObject"))
	static UUKUISubsystem* Get(const UObject* WorldContextObject);

	/** Главное меню (MP4-фон + кнопки). */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void ShowMainMenu();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void HideMainMenu();

	/** Загрузочный экран с MP4. */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void ShowLoadingScreen(const FString& StatusText = TEXT("Загрузка..."));

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void HideLoadingScreen();

	UFUNCTION(BlueprintPure, Category = "UncleKirill|UI")
	bool IsMainMenuOpen() const;

	/** Меню паузы (ESC в игре). */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void ShowPauseMenu();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void HidePauseMenu();

	/** ESC: открыть/закрыть паузу (не работает поверх главного меню). */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void TogglePauseMenu();

	UFUNCTION(BlueprintPure, Category = "UncleKirill|UI")
	bool IsPauseMenuOpen() const;

	/** Игровой HUD (HP/MP/сообщения) — после Старт / Продолжить. */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void ShowGameplayHud();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void HideGameplayHud();

	/** Единая точка: курсор / InputMode / pause по текущим открытым экранам. */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void SyncInputMode();

	/** Старт игры: чёрный экран → этапы загрузки → fade в главное меню. */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void StartBootFlow();

	/**
	 * Плавный вход в геймплей из меню:
	 * fade out меню → loading → подготовка → fade in HUD/мир.
	 */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void BeginEnterGameplay(bool bContinueSave);

	void SetLoadingProgress(float Progress01, const FString& Status, const FString& Tip = FString());
	void CameraFadeToBlack(float Duration);
	void CameraFadeFromBlack(float Duration);

protected:
	void SetPlayerGameplayPaused(bool bPaused);
	APlayerController* GetLocalPC() const;
	void CenterMouse(APlayerController* PC) const;
	void ScheduleBootStep(float DelaySec);
	void RunBootStep();
	void ScheduleEnterStep(float DelaySec);
	void RunEnterStep();

	UPROPERTY() TObjectPtr<UUKMainMenuWidget> MainMenuWidget;
	UPROPERTY() TObjectPtr<UUKLoadingScreenWidget> LoadingScreenWidget;
	UPROPERTY() TObjectPtr<UUKPauseMenuWidget> PauseMenuWidget;
	UPROPERTY() TObjectPtr<class UUKRuntimeHudWidget> GameplayHudWidget;

	FTimerHandle BootTimer;
	FTimerHandle EnterTimer;
	int32 BootStepIndex = 0;
	int32 EnterStepIndex = 0;
	bool bBootRunning = false;
	bool bEnterRunning = false;
	bool bEnterContinueSave = false;
};

/**
 * Базовый HUD. Создай WBP наследника в Editor и назначь в GameMode / создай из C++.
 * Bindings: слушай UUKUISubsystem + UUKGameEventsSubsystem.
 */
UCLASS(Abstract, Blueprintable)
class UNCLEKIRILL_API UUKHudWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintNativeEvent, Category = "UncleKirill|UI")
	void OnHudMessageReceived(const FString& Message);

	UFUNCTION(BlueprintNativeEvent, Category = "UncleKirill|UI")
	void OnVitalsChanged(int32 HP, int32 MaxHP, int32 MP, int32 MaxMP);

	UFUNCTION(BlueprintNativeEvent, Category = "UncleKirill|UI")
	void OnMoneyChangedUI(int32 Money);

protected:
	UFUNCTION() void HandleHudMessage(const FString& Message);
	UFUNCTION() void HandleHealth(int32 Current, int32 Max);
	UFUNCTION() void HandleMana(int32 Current, int32 Max);
	UFUNCTION() void HandleMoney(int32 Money);

	int32 CachedHP = 100, CachedMaxHP = 100, CachedMP = 50, CachedMaxMP = 50;
};
