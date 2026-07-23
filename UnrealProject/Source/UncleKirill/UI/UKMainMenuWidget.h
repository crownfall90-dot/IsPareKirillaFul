// Copyright IsPareKirillaFul.
// Главное меню: cover-фон, сетка кнопок, настройки, вход в игру.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UKMainMenuWidget.generated.h"

class UImage;
class UButton;
class UTextBlock;
class UVerticalBox;
class UBorder;
class USlider;
class UUKMenuMediaBackdrop;

UCLASS()
class UNCLEKIRILL_API UUKMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void RefreshContinueVisibility();
	void ResetSettingsPanel();

protected:
	UFUNCTION() void OnStartClicked();
	UFUNCTION() void OnContinueClicked();
	UFUNCTION() void OnSettingsClicked();
	UFUNCTION() void OnExitClicked();
	UFUNCTION() void OnSettingsBackClicked();

	UFUNCTION() void OnStartHovered();    UFUNCTION() void OnStartUnhovered();
	UFUNCTION() void OnContinueHovered(); UFUNCTION() void OnContinueUnhovered();
	UFUNCTION() void OnSettingsHovered(); UFUNCTION() void OnSettingsUnhovered();
	UFUNCTION() void OnExitHovered();     UFUNCTION() void OnExitUnhovered();

	UFUNCTION() void OnMasterVolumeChanged(float Value);
	UFUNCTION() void OnMusicVolumeChanged(float Value);
	UFUNCTION() void OnToggleFullscreen();
	UFUNCTION() void OnToggleVSync();

	void SetLabelHover(UTextBlock* Label, bool bHovered);
	UButton* MakeMenuButton(const FString& Label, UTextBlock*& OutLabel);
	void SyncSettingsFromAudio();
	void RefreshToggleLabels();
	UVerticalBox* MakeSliderRow(const FString& Caption, USlider*& OutSlider, UTextBlock*& OutValueText);

	float FadeAlpha = 0.f;

	UPROPERTY() TObjectPtr<UImage> BackgroundImage;
	UPROPERTY() TObjectPtr<UVerticalBox> MenuButtonsBox;
	UPROPERTY() TObjectPtr<UBorder> SettingsPanel;
	UPROPERTY() TObjectPtr<UButton> StartButton;
	UPROPERTY() TObjectPtr<UButton> ContinueButton;
	UPROPERTY() TObjectPtr<UButton> SettingsButton;
	UPROPERTY() TObjectPtr<UButton> ExitButton;
	UPROPERTY() TObjectPtr<UButton> SettingsBackButton;
	UPROPERTY() TObjectPtr<UButton> FullscreenToggleButton;
	UPROPERTY() TObjectPtr<UButton> VSyncToggleButton;
	UPROPERTY() TObjectPtr<UTextBlock> StartLabel;
	UPROPERTY() TObjectPtr<UTextBlock> ContinueLabel;
	UPROPERTY() TObjectPtr<UTextBlock> SettingsLabel;
	UPROPERTY() TObjectPtr<UTextBlock> ExitLabel;
	UPROPERTY() TObjectPtr<UTextBlock> FullscreenToggleLabel;
	UPROPERTY() TObjectPtr<UTextBlock> VSyncToggleLabel;
	UPROPERTY() TObjectPtr<UTextBlock> MasterValueText;
	UPROPERTY() TObjectPtr<UTextBlock> MusicValueText;
	UPROPERTY() TObjectPtr<USlider> MasterSlider;
	UPROPERTY() TObjectPtr<USlider> MusicSlider;
	UPROPERTY() TObjectPtr<UUKMenuMediaBackdrop> Backdrop;
};
