// Copyright Uncle Kirill.
// Меню паузы (ESC): Продолжить / Настройки / Выход в главное меню.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UKPauseMenuWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;
class UBorder;

UCLASS()
class UNCLEKIRILL_API UUKPauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

protected:
	UFUNCTION() void OnResume();
	UFUNCTION() void OnSettings();
	UFUNCTION() void OnQuitToMenu();
	UFUNCTION() void OnSettingsBack();

	UFUNCTION() void OnResumeHover();   UFUNCTION() void OnResumeUnhover();
	UFUNCTION() void OnSettingsHover();  UFUNCTION() void OnSettingsUnhover();
	UFUNCTION() void OnQuitHover();      UFUNCTION() void OnQuitUnhover();

	void SetLabelHover(UTextBlock* Label, bool bHovered);
	UButton* MakeButton(const FString& Label, UTextBlock*& OutLabel);
	void ResetSettingsPanel();

	UPROPERTY() TObjectPtr<UVerticalBox> ButtonsBox;
	UPROPERTY() TObjectPtr<UBorder> SettingsPanel;
	UPROPERTY() TObjectPtr<UButton> ResumeButton;
	UPROPERTY() TObjectPtr<UButton> SettingsButton;
	UPROPERTY() TObjectPtr<UButton> QuitButton;
	UPROPERTY() TObjectPtr<UButton> SettingsBackButton;
	UPROPERTY() TObjectPtr<UTextBlock> ResumeLabel;
	UPROPERTY() TObjectPtr<UTextBlock> SettingsLabel;
	UPROPERTY() TObjectPtr<UTextBlock> QuitLabel;
};
