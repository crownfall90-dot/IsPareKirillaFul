// Copyright IsPareKirillaFul.
// Минимальный loading: фото на весь экран, «Загрузка», %, полоска.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UKLoadingScreenWidget.generated.h"

class UImage;
class UTextBlock;
class UProgressBar;
class UUKMenuMediaBackdrop;

UCLASS()
class UNCLEKIRILL_API UUKLoadingScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void SetStatusText(const FString& Text);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void SetProgress(float In01);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|UI")
	void SetTip(const FString& Tip);

	void SetFadeTarget(float Target, float DurationSec);
	bool IsFadeSettled() const;

protected:
	UPROPERTY() TObjectPtr<UImage> BackgroundImage;
	UPROPERTY() TObjectPtr<UTextBlock> StatusText;
	UPROPERTY() TObjectPtr<UTextBlock> PercentText;
	UPROPERTY() TObjectPtr<UProgressBar> ProgressBar;
	UPROPERTY() TObjectPtr<UUKMenuMediaBackdrop> Backdrop;

	float DisplayProgress = 0.f;
	float TargetProgress = 0.f;
	float FadeCurrent = 0.f;
	float FadeTarget = 1.f;
	float FadeSpeed = 1.5f;
};
