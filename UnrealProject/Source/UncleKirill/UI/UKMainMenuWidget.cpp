// Copyright IsPareKirillaFul.
#include "UKMainMenuWidget.h"
#include "UKMenuMediaBackdrop.h"
#include "UKUISubsystem.h"
#include "UKAudioSubsystem.h"
#include "UKSaveGame.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/Border.h"
#include "Components/SizeBox.h"
#include "Components/SizeBoxSlot.h"
#include "Components/ScaleBox.h"
#include "Components/ScaleBoxSlot.h"
#include "Components/Slider.h"
#include "Components/Spacer.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"
#include "UncleKirill.h"

namespace UKMenuStyle
{
	static const FLinearColor TextWhite(0.96f, 0.95f, 0.92f, 0.96f);
	static const FLinearColor TextMuted(0.78f, 0.74f, 0.68f, 0.85f);
	static const FLinearColor Gold(0.90f, 0.72f, 0.36f, 1.f);
	static const FLinearColor Shadow(0.f, 0.f, 0.f, 0.85f);
	static const float MenuColWidth = 360.f;
	static const float RowHeight = 52.f;
}

TSharedRef<SWidget> UUKMainMenuWidget::RebuildWidget()
{
	if (!WidgetTree->RootWidget)
	{
		UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Root"));
		WidgetTree->RootWidget = Root;

		UOverlay* Overlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("Overlay"));
		if (UCanvasPanelSlot* OverlaySlot = Root->AddChildToCanvas(Overlay))
		{
			OverlaySlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
			OverlaySlot->SetOffsets(FMargin(0.f));
		}

		UScaleBox* Cover = WidgetTree->ConstructWidget<UScaleBox>(UScaleBox::StaticClass(), TEXT("Cover"));
		Cover->SetStretch(EStretch::ScaleToFill);
		Cover->SetStretchDirection(EStretchDirection::Both);
		if (UOverlaySlot* CoverSlot = Overlay->AddChildToOverlay(Cover))
		{
			CoverSlot->SetHorizontalAlignment(HAlign_Fill);
			CoverSlot->SetVerticalAlignment(VAlign_Fill);
		}

		BackgroundImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("Background"));
		if (UScaleBoxSlot* ImgSlot = Cast<UScaleBoxSlot>(Cover->AddChild(BackgroundImage)))
		{
			ImgSlot->SetHorizontalAlignment(HAlign_Fill);
			ImgSlot->SetVerticalAlignment(VAlign_Fill);
		}

		UBorder* LeftDim = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("LeftDim"));
		LeftDim->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.28f));
		if (UOverlaySlot* DimSlot = Overlay->AddChildToOverlay(LeftDim))
		{
			DimSlot->SetHorizontalAlignment(HAlign_Left);
			DimSlot->SetVerticalAlignment(VAlign_Fill);
		}
		if (USizeBox* DimSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("DimSize")))
		{
			DimSize->SetWidthOverride(480.f);
			LeftDim->AddChild(DimSize);
		}

		USizeBox* MenuCol = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("MenuCol"));
		MenuCol->SetWidthOverride(UKMenuStyle::MenuColWidth);
		if (UOverlaySlot* LeftSlot = Overlay->AddChildToOverlay(MenuCol))
		{
			LeftSlot->SetHorizontalAlignment(HAlign_Left);
			LeftSlot->SetVerticalAlignment(VAlign_Center);
			LeftSlot->SetPadding(FMargin(96.f, 0.f, 0.f, 24.f));
		}

		MenuButtonsBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Buttons"));
		MenuCol->AddChild(MenuButtonsBox);

		UTextBlock* StartLbl = nullptr;
		UTextBlock* ContinueLbl = nullptr;
		UTextBlock* SettingsLbl = nullptr;
		UTextBlock* ExitLbl = nullptr;
		StartButton = MakeMenuButton(TEXT("Начать играть"), StartLbl);
		ContinueButton = MakeMenuButton(TEXT("Продолжить"), ContinueLbl);
		SettingsButton = MakeMenuButton(TEXT("Настройки"), SettingsLbl);
		ExitButton = MakeMenuButton(TEXT("Выход"), ExitLbl);
		StartLabel = StartLbl;
		ContinueLabel = ContinueLbl;
		SettingsLabel = SettingsLbl;
		ExitLabel = ExitLbl;

		auto AddBtn = [&](UButton* Btn)
		{
			USizeBox* Cell = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
			Cell->SetWidthOverride(UKMenuStyle::MenuColWidth);
			Cell->SetHeightOverride(UKMenuStyle::RowHeight);
			if (USizeBoxSlot* CellSlot = Cast<USizeBoxSlot>(Cell->AddChild(Btn)))
			{
				CellSlot->SetHorizontalAlignment(HAlign_Fill);
				CellSlot->SetVerticalAlignment(VAlign_Fill);
			}
			if (UVerticalBoxSlot* S = MenuButtonsBox->AddChildToVerticalBox(Cell))
			{
				S->SetPadding(FMargin(0.f, 6.f));
				S->SetHorizontalAlignment(HAlign_Fill);
			}
		};
		AddBtn(StartButton);
		AddBtn(ContinueButton);
		AddBtn(SettingsButton);
		AddBtn(ExitButton);

		// ----- Settings card -----
		SettingsPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("SettingsPanel"));
		SettingsPanel->SetBrushColor(FLinearColor(0.04f, 0.03f, 0.025f, 0.92f));
		SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
		if (UOverlaySlot* SetSlot = Overlay->AddChildToOverlay(SettingsPanel))
		{
			SetSlot->SetHorizontalAlignment(HAlign_Center);
			SetSlot->SetVerticalAlignment(VAlign_Center);
			SetSlot->SetPadding(FMargin(24.f));
		}

		USizeBox* SettingsSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("SettingsSize"));
		SettingsSize->SetWidthOverride(460.f);
		SettingsPanel->AddChild(SettingsSize);

		UVerticalBox* SettingsBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("SettingsBox"));
		SettingsSize->AddChild(SettingsBox);

		UTextBlock* SettingsTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsTitle"));
		SettingsTitle->SetText(FText::FromString(TEXT("Настройки")));
		SettingsTitle->SetColorAndOpacity(UKMenuStyle::TextWhite);
		SettingsTitle->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 28));
		SettingsTitle->SetShadowOffset(FVector2D(1.f, 1.f));
		SettingsTitle->SetShadowColorAndOpacity(UKMenuStyle::Shadow);
		if (UVerticalBoxSlot* TS = SettingsBox->AddChildToVerticalBox(SettingsTitle))
		{
			TS->SetPadding(FMargin(28.f, 26.f, 28.f, 18.f));
			TS->SetHorizontalAlignment(HAlign_Center);
		}

		USlider* MasterSliderRaw = nullptr;
		UTextBlock* MasterValueRaw = nullptr;
		if (UVerticalBox* MasterRow = MakeSliderRow(TEXT("Общая громкость"), MasterSliderRaw, MasterValueRaw))
		{
			MasterSlider = MasterSliderRaw;
			MasterValueText = MasterValueRaw;
			if (UVerticalBoxSlot* S = SettingsBox->AddChildToVerticalBox(MasterRow))
			{
				S->SetPadding(FMargin(28.f, 8.f, 28.f, 8.f));
			}
		}
		USlider* MusicSliderRaw = nullptr;
		UTextBlock* MusicValueRaw = nullptr;
		if (UVerticalBox* MusicRow = MakeSliderRow(TEXT("Музыка"), MusicSliderRaw, MusicValueRaw))
		{
			MusicSlider = MusicSliderRaw;
			MusicValueText = MusicValueRaw;
			if (UVerticalBoxSlot* S = SettingsBox->AddChildToVerticalBox(MusicRow))
			{
				S->SetPadding(FMargin(28.f, 8.f, 28.f, 8.f));
			}
		}

		UTextBlock* FsLbl = nullptr;
		FullscreenToggleButton = MakeMenuButton(TEXT("Полный экран: Вкл"), FsLbl);
		FullscreenToggleLabel = FsLbl;
		if (FullscreenToggleLabel)
		{
			FullscreenToggleLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 20));
		}
		if (UVerticalBoxSlot* S = SettingsBox->AddChildToVerticalBox(FullscreenToggleButton))
		{
			S->SetPadding(FMargin(28.f, 14.f, 28.f, 4.f));
			S->SetHorizontalAlignment(HAlign_Fill);
		}

		UTextBlock* VsLbl = nullptr;
		VSyncToggleButton = MakeMenuButton(TEXT("VSync: Вкл"), VsLbl);
		VSyncToggleLabel = VsLbl;
		if (VSyncToggleLabel)
		{
			VSyncToggleLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 20));
		}
		if (UVerticalBoxSlot* S = SettingsBox->AddChildToVerticalBox(VSyncToggleButton))
		{
			S->SetPadding(FMargin(28.f, 4.f, 28.f, 10.f));
			S->SetHorizontalAlignment(HAlign_Fill);
		}

		UTextBlock* BackLbl = nullptr;
		SettingsBackButton = MakeMenuButton(TEXT("Назад"), BackLbl);
		if (BackLbl)
		{
			BackLbl->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 22));
		}
		if (UVerticalBoxSlot* BackSlot = SettingsBox->AddChildToVerticalBox(SettingsBackButton))
		{
			BackSlot->SetPadding(FMargin(28.f, 12.f, 28.f, 26.f));
			BackSlot->SetHorizontalAlignment(HAlign_Center);
		}
	}

	return Super::RebuildWidget();
}

UVerticalBox* UUKMainMenuWidget::MakeSliderRow(const FString& Caption, USlider*& OutSlider, UTextBlock*& OutValueText)
{
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());

	UHorizontalBox* Head = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
	Col->AddChildToVerticalBox(Head);

	UTextBlock* Cap = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	Cap->SetText(FText::FromString(Caption));
	Cap->SetColorAndOpacity(UKMenuStyle::TextMuted);
	Cap->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 15));
	if (UHorizontalBoxSlot* HS = Head->AddChildToHorizontalBox(Cap))
	{
		HS->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		HS->SetVerticalAlignment(VAlign_Center);
	}

	OutValueText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	OutValueText->SetText(FText::FromString(TEXT("0%")));
	OutValueText->SetColorAndOpacity(UKMenuStyle::TextWhite);
	OutValueText->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 15));
	if (UHorizontalBoxSlot* VS = Head->AddChildToHorizontalBox(OutValueText))
	{
		VS->SetHorizontalAlignment(HAlign_Right);
		VS->SetVerticalAlignment(VAlign_Center);
	}

	USizeBox* SliderBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
	SliderBox->SetHeightOverride(28.f);
	if (UVerticalBoxSlot* SS = Col->AddChildToVerticalBox(SliderBox))
	{
		SS->SetPadding(FMargin(0.f, 6.f, 0.f, 0.f));
	}

	OutSlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass());
	OutSlider->SetValue(0.5f);
	OutSlider->SetStepSize(0.01f);
	FSliderStyle Style = OutSlider->GetWidgetStyle();
	Style.NormalBarImage.TintColor = FSlateColor(FLinearColor(1.f, 1.f, 1.f, 0.22f));
	Style.HoveredBarImage.TintColor = FSlateColor(FLinearColor(1.f, 1.f, 1.f, 0.30f));
	Style.NormalThumbImage.TintColor = FSlateColor(UKMenuStyle::Gold);
	Style.HoveredThumbImage.TintColor = FSlateColor(UKMenuStyle::TextWhite);
	OutSlider->SetWidgetStyle(Style);
	SliderBox->AddChild(OutSlider);

	return Col;
}

UButton* UUKMainMenuWidget::MakeMenuButton(const FString& Label, UTextBlock*& OutLabel)
{
	UButton* Btn = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	FButtonStyle Style = Btn->GetStyle();
	Style.Normal.DrawAs = ESlateBrushDrawType::NoDrawType;
	Style.Hovered.DrawAs = ESlateBrushDrawType::NoDrawType;
	Style.Pressed.DrawAs = ESlateBrushDrawType::NoDrawType;
	Btn->SetStyle(Style);

	OutLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	OutLabel->SetText(FText::FromString(Label));
	OutLabel->SetColorAndOpacity(UKMenuStyle::TextWhite);
	OutLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 28));
	OutLabel->SetShadowOffset(FVector2D(2.f, 2.f));
	OutLabel->SetShadowColorAndOpacity(UKMenuStyle::Shadow);
	OutLabel->SetJustification(ETextJustify::Left);
	Btn->AddChild(OutLabel);
	return Btn;
}

void UUKMainMenuWidget::SetLabelHover(UTextBlock* Label, bool bHovered)
{
	if (!Label) return;
	Label->SetColorAndOpacity(bHovered ? UKMenuStyle::Gold : UKMenuStyle::TextWhite);
	Label->SetRenderTranslation(bHovered ? FVector2D(8.f, 0.f) : FVector2D::ZeroVector);
}

void UUKMainMenuWidget::OnStartHovered()      { SetLabelHover(StartLabel, true); }
void UUKMainMenuWidget::OnStartUnhovered()    { SetLabelHover(StartLabel, false); }
void UUKMainMenuWidget::OnContinueHovered()   { SetLabelHover(ContinueLabel, true); }
void UUKMainMenuWidget::OnContinueUnhovered() { SetLabelHover(ContinueLabel, false); }
void UUKMainMenuWidget::OnSettingsHovered()   { SetLabelHover(SettingsLabel, true); }
void UUKMainMenuWidget::OnSettingsUnhovered() { SetLabelHover(SettingsLabel, false); }
void UUKMainMenuWidget::OnExitHovered()       { SetLabelHover(ExitLabel, true); }
void UUKMainMenuWidget::OnExitUnhovered()     { SetLabelHover(ExitLabel, false); }

void UUKMainMenuWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (FadeAlpha < 1.f)
	{
		FadeAlpha = FMath::Min(1.f, FadeAlpha + InDeltaTime / 0.9f);
		SetRenderOpacity(FadeAlpha);
	}
}

void UUKMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (StartButton) StartButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnStartClicked);
	if (ContinueButton) ContinueButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnContinueClicked);
	if (SettingsButton) SettingsButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnSettingsClicked);
	if (ExitButton) ExitButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnExitClicked);
	if (SettingsBackButton) SettingsBackButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnSettingsBackClicked);
	if (FullscreenToggleButton) FullscreenToggleButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnToggleFullscreen);
	if (VSyncToggleButton) VSyncToggleButton->OnClicked.AddDynamic(this, &UUKMainMenuWidget::OnToggleVSync);
	if (MasterSlider) MasterSlider->OnValueChanged.AddDynamic(this, &UUKMainMenuWidget::OnMasterVolumeChanged);
	if (MusicSlider) MusicSlider->OnValueChanged.AddDynamic(this, &UUKMainMenuWidget::OnMusicVolumeChanged);

	if (StartButton)    { StartButton->OnHovered.AddDynamic(this, &UUKMainMenuWidget::OnStartHovered);       StartButton->OnUnhovered.AddDynamic(this, &UUKMainMenuWidget::OnStartUnhovered); }
	if (ContinueButton) { ContinueButton->OnHovered.AddDynamic(this, &UUKMainMenuWidget::OnContinueHovered); ContinueButton->OnUnhovered.AddDynamic(this, &UUKMainMenuWidget::OnContinueUnhovered); }
	if (SettingsButton) { SettingsButton->OnHovered.AddDynamic(this, &UUKMainMenuWidget::OnSettingsHovered); SettingsButton->OnUnhovered.AddDynamic(this, &UUKMainMenuWidget::OnSettingsUnhovered); }
	if (ExitButton)     { ExitButton->OnHovered.AddDynamic(this, &UUKMainMenuWidget::OnExitHovered);         ExitButton->OnUnhovered.AddDynamic(this, &UUKMainMenuWidget::OnExitUnhovered); }

	FadeAlpha = 0.f;
	SetRenderOpacity(0.f);

	Backdrop = NewObject<UUKMenuMediaBackdrop>(this);
	if (BackgroundImage && Backdrop)
	{
		Backdrop->Start(this, BackgroundImage, TEXT("Movies/UI/MainMenu_Still.png"), true);
	}

	SetIsFocusable(true);
	RefreshContinueVisibility();
	ResetSettingsPanel();
	SetVisibility(ESlateVisibility::Visible);
}

void UUKMainMenuWidget::NativeDestruct()
{
	if (Backdrop)
	{
		Backdrop->Stop();
		Backdrop = nullptr;
	}
	Super::NativeDestruct();
}

void UUKMainMenuWidget::RefreshContinueVisibility()
{
	const bool bHasSave = UUKSaveGame::DoesSaveExist();
	if (ContinueButton)
	{
		ContinueButton->SetVisibility(bHasSave ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UUKMainMenuWidget::ResetSettingsPanel()
{
	if (SettingsPanel)
	{
		SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (MenuButtonsBox)
	{
		MenuButtonsBox->SetVisibility(ESlateVisibility::Visible);
	}
}

void UUKMainMenuWidget::SyncSettingsFromAudio()
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		if (MasterSlider)
		{
			MasterSlider->SetValue(Audio->GetMasterVolume());
			OnMasterVolumeChanged(Audio->GetMasterVolume());
		}
		if (MusicSlider)
		{
			MusicSlider->SetValue(Audio->GetMusicVolume());
			OnMusicVolumeChanged(Audio->GetMusicVolume());
		}
	}
	RefreshToggleLabels();
}

void UUKMainMenuWidget::RefreshToggleLabels()
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		if (FullscreenToggleLabel)
		{
			FullscreenToggleLabel->SetText(FText::FromString(
				Audio->IsFullscreenEnabled() ? TEXT("Полный экран: Вкл") : TEXT("Полный экран: Выкл")));
		}
		if (VSyncToggleLabel)
		{
			VSyncToggleLabel->SetText(FText::FromString(
				Audio->IsVSyncEnabled() ? TEXT("VSync: Вкл") : TEXT("VSync: Выкл")));
		}
	}
}

void UUKMainMenuWidget::OnStartClicked()
{
	UE_LOG(LogUncleKirill, Log, TEXT("MainMenu: Начать играть"));
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->BeginEnterGameplay(false);
	}
}

void UUKMainMenuWidget::OnContinueClicked()
{
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->BeginEnterGameplay(true);
	}
}

void UUKMainMenuWidget::OnSettingsClicked()
{
	if (SettingsPanel)
	{
		SettingsPanel->SetVisibility(ESlateVisibility::Visible);
	}
	if (MenuButtonsBox)
	{
		MenuButtonsBox->SetVisibility(ESlateVisibility::Collapsed);
	}
	SyncSettingsFromAudio();
}

void UUKMainMenuWidget::OnSettingsBackClicked()
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		Audio->SaveUserPrefs();
	}
	ResetSettingsPanel();
}

void UUKMainMenuWidget::OnMasterVolumeChanged(float Value)
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		Audio->SetMasterVolume(Value);
	}
	if (MasterValueText)
	{
		MasterValueText->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), FMath::RoundToInt(Value * 100.f))));
	}
}

void UUKMainMenuWidget::OnMusicVolumeChanged(float Value)
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		Audio->SetMusicVolume(Value);
	}
	if (MusicValueText)
	{
		MusicValueText->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), FMath::RoundToInt(Value * 100.f))));
	}
}

void UUKMainMenuWidget::OnToggleFullscreen()
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		Audio->SetFullscreenEnabled(!Audio->IsFullscreenEnabled());
		RefreshToggleLabels();
	}
}

void UUKMainMenuWidget::OnToggleVSync()
{
	if (UUKAudioSubsystem* Audio = UUKAudioSubsystem::Get(this))
	{
		Audio->SetVSyncEnabled(!Audio->IsVSyncEnabled());
		RefreshToggleLabels();
	}
}

void UUKMainMenuWidget::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
