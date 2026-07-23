// Copyright IsPareKirillaFul.
#include "UKLoadingScreenWidget.h"
#include "UKMenuMediaBackdrop.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/ScaleBox.h"
#include "Components/ScaleBoxSlot.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"

TSharedRef<SWidget> UUKLoadingScreenWidget::RebuildWidget()
{
	if (!WidgetTree->RootWidget)
	{
		UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Root"));
		WidgetTree->RootWidget = Root;

		UOverlay* Overlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("Overlay"));
		if (UCanvasPanelSlot* S = Root->AddChildToCanvas(Overlay))
		{
			S->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
			S->SetOffsets(FMargin(0.f));
		}

		// Cover-fill: фото/видео без чёрных полос.
		UScaleBox* Cover = WidgetTree->ConstructWidget<UScaleBox>(UScaleBox::StaticClass(), TEXT("Cover"));
		Cover->SetStretch(EStretch::ScaleToFill);
		Cover->SetStretchDirection(EStretchDirection::Both);
		if (UOverlaySlot* CoverSlot = Overlay->AddChildToOverlay(Cover))
		{
			CoverSlot->SetHorizontalAlignment(HAlign_Fill);
			CoverSlot->SetVerticalAlignment(VAlign_Fill);
		}

		BackgroundImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("Background"));
		BackgroundImage->SetColorAndOpacity(FLinearColor(0.08f, 0.07f, 0.06f, 1.f));
		if (UScaleBoxSlot* ImgSlot = Cast<UScaleBoxSlot>(Cover->AddChild(BackgroundImage)))
		{
			ImgSlot->SetHorizontalAlignment(HAlign_Fill);
			ImgSlot->SetVerticalAlignment(VAlign_Fill);
		}

		UVerticalBox* Bottom = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Bottom"));
		if (UOverlaySlot* Bot = Overlay->AddChildToOverlay(Bottom))
		{
			Bot->SetHorizontalAlignment(HAlign_Center);
			Bot->SetVerticalAlignment(VAlign_Bottom);
			Bot->SetPadding(FMargin(40.f, 0.f, 40.f, 56.f));
		}

		StatusText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Status"));
		StatusText->SetText(FText::FromString(TEXT("Загрузка")));
		StatusText->SetColorAndOpacity(FLinearColor(0.95f, 0.95f, 0.95f, 0.95f));
		StatusText->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 20));
		StatusText->SetShadowOffset(FVector2D(1.f, 1.f));
		StatusText->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.7f));
		if (UVerticalBoxSlot* SS = Bottom->AddChildToVerticalBox(StatusText))
		{
			SS->SetPadding(FMargin(0.f, 0.f, 0.f, 12.f));
			SS->SetHorizontalAlignment(HAlign_Center);
		}

		USizeBox* BarBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("BarBox"));
		BarBox->SetWidthOverride(420.f);
		BarBox->SetHeightOverride(6.f);
		if (UVerticalBoxSlot* BBS = Bottom->AddChildToVerticalBox(BarBox))
		{
			BBS->SetPadding(FMargin(0.f, 0.f, 0.f, 10.f));
			BBS->SetHorizontalAlignment(HAlign_Center);
		}

		ProgressBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("Progress"));
		ProgressBar->SetPercent(0.f);
		FProgressBarStyle BarStyle = ProgressBar->GetWidgetStyle();
		BarStyle.BackgroundImage.TintColor = FSlateColor(FLinearColor(1.f, 1.f, 1.f, 0.18f));
		BarStyle.FillImage.TintColor = FSlateColor(FLinearColor(1.f, 1.f, 1.f, 0.92f));
		ProgressBar->SetWidgetStyle(BarStyle);
		BarBox->AddChild(ProgressBar);

		PercentText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Percent"));
		PercentText->SetText(FText::FromString(TEXT("0%")));
		PercentText->SetColorAndOpacity(FLinearColor(0.92f, 0.92f, 0.92f, 0.9f));
		PercentText->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 14));
		PercentText->SetShadowOffset(FVector2D(1.f, 1.f));
		PercentText->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.65f));
		if (UVerticalBoxSlot* PS = Bottom->AddChildToVerticalBox(PercentText))
		{
			PS->SetHorizontalAlignment(HAlign_Center);
		}
	}
	return Super::RebuildWidget();
}

void UUKLoadingScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	FadeCurrent = 0.f;
	FadeTarget = 1.f;
	SetRenderOpacity(0.f);

	if (StatusText)
	{
		StatusText->SetText(FText::FromString(TEXT("Загрузка")));
	}

	Backdrop = NewObject<UUKMenuMediaBackdrop>(this);
	if (BackgroundImage && Backdrop)
	{
		if (!Backdrop->Start(this, BackgroundImage, TEXT("Movies/UI/LoadingScreen_Still.png"), true))
		{
			if (!Backdrop->Start(this, BackgroundImage, TEXT("Movies/UI/MainMenu_Still.png"), true))
			{
				Backdrop->Start(this, BackgroundImage, TEXT("Movies/UI/LoadingScreen_Loop.mp4"), true);
			}
		}
	}
}

void UUKLoadingScreenWidget::NativeDestruct()
{
	if (Backdrop)
	{
		Backdrop->Stop();
		Backdrop = nullptr;
	}
	Super::NativeDestruct();
}

void UUKLoadingScreenWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	DisplayProgress = FMath::FInterpTo(DisplayProgress, TargetProgress, InDeltaTime, 6.f);
	if (ProgressBar) ProgressBar->SetPercent(DisplayProgress);
	if (PercentText)
	{
		PercentText->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), FMath::RoundToInt(DisplayProgress * 100.f))));
	}

	if (!FMath::IsNearlyEqual(FadeCurrent, FadeTarget, 0.01f))
	{
		FadeCurrent = FMath::FInterpConstantTo(FadeCurrent, FadeTarget, InDeltaTime, FadeSpeed);
		SetRenderOpacity(FadeCurrent);
	}
	else
	{
		FadeCurrent = FadeTarget;
		SetRenderOpacity(FadeCurrent);
	}
}

void UUKLoadingScreenWidget::SetStatusText(const FString& Text)
{
	// Минимализм: всегда одно слово.
	if (StatusText)
	{
		StatusText->SetText(FText::FromString(TEXT("Загрузка")));
	}
	(void)Text;
}

void UUKLoadingScreenWidget::SetProgress(float In01)
{
	TargetProgress = FMath::Clamp(In01, 0.f, 1.f);
}

void UUKLoadingScreenWidget::SetTip(const FString& Tip)
{
	(void)Tip;
}

void UUKLoadingScreenWidget::SetFadeTarget(float Target, float DurationSec)
{
	FadeTarget = FMath::Clamp(Target, 0.f, 1.f);
	FadeSpeed = (DurationSec > KINDA_SMALL_NUMBER)
		? FMath::Abs(FadeTarget - FadeCurrent) / DurationSec
		: 10.f;
	FadeSpeed = FMath::Max(FadeSpeed, 0.35f);
}

bool UUKLoadingScreenWidget::IsFadeSettled() const
{
	return FMath::IsNearlyEqual(FadeCurrent, FadeTarget, 0.02f);
}
