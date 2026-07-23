// Copyright Uncle Kirill.
#include "UKPauseMenuWidget.h"
#include "UKGameInstance.h"
#include "UKUISubsystem.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/Border.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "UncleKirill.h"

namespace UKPauseStyle
{
	static const FLinearColor White(0.96f, 0.95f, 0.92f, 0.96f);
	static const FLinearColor Muted(0.86f, 0.68f, 0.33f, 0.7f);
	static const FLinearColor Gold(0.90f, 0.72f, 0.36f, 1.f);
	static const FLinearColor Shadow(0.f, 0.f, 0.f, 0.85f);
}

TSharedRef<SWidget> UUKPauseMenuWidget::RebuildWidget()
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

		// Затемнение геймплея.
		UBorder* Dim = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Dim"));
		Dim->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.62f));
		if (UOverlaySlot* DS = Overlay->AddChildToOverlay(Dim))
		{
			DS->SetHorizontalAlignment(HAlign_Fill);
			DS->SetVerticalAlignment(VAlign_Fill);
		}

		UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Col"));
		if (UOverlaySlot* CS = Overlay->AddChildToOverlay(Col))
		{
			CS->SetHorizontalAlignment(HAlign_Center);
			CS->SetVerticalAlignment(VAlign_Center);
		}

		UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Title"));
		Title->SetText(FText::FromString(TEXT("ПАУЗА")));
		Title->SetColorAndOpacity(UKPauseStyle::Gold);
		Title->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 52));
		Title->SetShadowOffset(FVector2D(2.f, 2.f));
		Title->SetShadowColorAndOpacity(UKPauseStyle::Shadow);
		if (UVerticalBoxSlot* TS = Col->AddChildToVerticalBox(Title))
		{
			TS->SetHorizontalAlignment(HAlign_Center);
			TS->SetPadding(FMargin(0.f, 0.f, 0.f, 34.f));
		}

		ButtonsBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Buttons"));
		Col->AddChildToVerticalBox(ButtonsBox);

		UTextBlock* RLbl = nullptr; UTextBlock* SLbl = nullptr; UTextBlock* QLbl = nullptr;
		ResumeButton   = MakeButton(TEXT("Продолжить"), RLbl);
		SettingsButton = MakeButton(TEXT("Настройки"), SLbl);
		QuitButton     = MakeButton(TEXT("Выход в главное меню"), QLbl);
		ResumeLabel = RLbl; SettingsLabel = SLbl; QuitLabel = QLbl;

		auto Add = [&](UButton* B)
		{
			if (UVerticalBoxSlot* S = ButtonsBox->AddChildToVerticalBox(B))
			{
				S->SetPadding(FMargin(0.f, 9.f));
				S->SetHorizontalAlignment(HAlign_Center);
			}
		};
		Add(ResumeButton);
		Add(SettingsButton);
		Add(QuitButton);

		// Панель настроек (заглушка).
		SettingsPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("SettingsPanel"));
		SettingsPanel->SetBrushColor(FLinearColor(0.05f, 0.04f, 0.03f, 0.92f));
		SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
		if (UOverlaySlot* PS = Overlay->AddChildToOverlay(SettingsPanel))
		{
			PS->SetHorizontalAlignment(HAlign_Center);
			PS->SetVerticalAlignment(VAlign_Center);
		}
		UVerticalBox* SBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("SBox"));
		SettingsPanel->AddChild(SBox);

		UTextBlock* ST = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ST"));
		ST->SetText(FText::FromString(TEXT("Настройки")));
		ST->SetColorAndOpacity(UKPauseStyle::White);
		ST->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 30));
		if (UVerticalBoxSlot* S = SBox->AddChildToVerticalBox(ST))
		{
			S->SetHorizontalAlignment(HAlign_Center);
			S->SetPadding(FMargin(40.f, 26.f, 40.f, 12.f));
		}
		UTextBlock* SBody = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SBody"));
		SBody->SetText(FText::FromString(TEXT("Громкость, графика и управление —\nскоро здесь.")));
		SBody->SetColorAndOpacity(UKPauseStyle::Muted);
		SBody->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 16));
		SBody->SetJustification(ETextJustify::Center);
		if (UVerticalBoxSlot* S = SBox->AddChildToVerticalBox(SBody))
		{
			S->SetPadding(FMargin(40.f, 8.f, 40.f, 18.f));
		}
		UTextBlock* BackLbl = nullptr;
		SettingsBackButton = MakeButton(TEXT("Назад"), BackLbl);
		if (UVerticalBoxSlot* S = SBox->AddChildToVerticalBox(SettingsBackButton))
		{
			S->SetHorizontalAlignment(HAlign_Center);
			S->SetPadding(FMargin(40.f, 6.f, 40.f, 26.f));
		}
	}
	return Super::RebuildWidget();
}

UButton* UUKPauseMenuWidget::MakeButton(const FString& Label, UTextBlock*& OutLabel)
{
	UButton* Btn = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	FButtonStyle Style = Btn->GetStyle();
	Style.Normal.DrawAs = ESlateBrushDrawType::NoDrawType;
	Style.Hovered.DrawAs = ESlateBrushDrawType::NoDrawType;
	Style.Pressed.DrawAs = ESlateBrushDrawType::NoDrawType;
	Btn->SetStyle(Style);

	OutLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	OutLabel->SetText(FText::FromString(Label.ToUpper()));
	OutLabel->SetColorAndOpacity(UKPauseStyle::White);
	OutLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 30));
	OutLabel->SetShadowOffset(FVector2D(2.f, 2.f));
	OutLabel->SetShadowColorAndOpacity(UKPauseStyle::Shadow);
	Btn->AddChild(OutLabel);
	return Btn;
}

void UUKPauseMenuWidget::SetLabelHover(UTextBlock* Label, bool bHovered)
{
	if (!Label) return;
	Label->SetColorAndOpacity(bHovered ? UKPauseStyle::Gold : UKPauseStyle::White);
	Label->SetRenderScale(bHovered ? FVector2D(1.06f, 1.06f) : FVector2D(1.f, 1.f));
}

void UUKPauseMenuWidget::OnResumeHover()    { SetLabelHover(ResumeLabel, true); }
void UUKPauseMenuWidget::OnResumeUnhover()  { SetLabelHover(ResumeLabel, false); }
void UUKPauseMenuWidget::OnSettingsHover()  { SetLabelHover(SettingsLabel, true); }
void UUKPauseMenuWidget::OnSettingsUnhover(){ SetLabelHover(SettingsLabel, false); }
void UUKPauseMenuWidget::OnQuitHover()      { SetLabelHover(QuitLabel, true); }
void UUKPauseMenuWidget::OnQuitUnhover()    { SetLabelHover(QuitLabel, false); }

void UUKPauseMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ResumeButton)   ResumeButton->OnClicked.AddDynamic(this, &UUKPauseMenuWidget::OnResume);
	if (SettingsButton) SettingsButton->OnClicked.AddDynamic(this, &UUKPauseMenuWidget::OnSettings);
	if (QuitButton)     QuitButton->OnClicked.AddDynamic(this, &UUKPauseMenuWidget::OnQuitToMenu);
	if (SettingsBackButton) SettingsBackButton->OnClicked.AddDynamic(this, &UUKPauseMenuWidget::OnSettingsBack);

	if (ResumeButton)   { ResumeButton->OnHovered.AddDynamic(this, &UUKPauseMenuWidget::OnResumeHover);     ResumeButton->OnUnhovered.AddDynamic(this, &UUKPauseMenuWidget::OnResumeUnhover); }
	if (SettingsButton) { SettingsButton->OnHovered.AddDynamic(this, &UUKPauseMenuWidget::OnSettingsHover); SettingsButton->OnUnhovered.AddDynamic(this, &UUKPauseMenuWidget::OnSettingsUnhover); }
	if (QuitButton)     { QuitButton->OnHovered.AddDynamic(this, &UUKPauseMenuWidget::OnQuitHover);         QuitButton->OnUnhovered.AddDynamic(this, &UUKPauseMenuWidget::OnQuitUnhover); }

	SetIsFocusable(true);
	ResetSettingsPanel();
}

void UUKPauseMenuWidget::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUKPauseMenuWidget::ResetSettingsPanel()
{
	if (SettingsPanel) SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
	if (ButtonsBox) ButtonsBox->SetVisibility(ESlateVisibility::Visible);
}

FReply UUKPauseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// ESC во время паузы — вернуться в игру (игровой ввод на паузе может не доходить).
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		OnResume();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UUKPauseMenuWidget::OnResume()
{
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->HidePauseMenu();
	}
	else
	{
		RemoveFromParent();
	}
}

void UUKPauseMenuWidget::OnSettings()
{
	if (SettingsPanel) SettingsPanel->SetVisibility(ESlateVisibility::Visible);
	if (ButtonsBox) ButtonsBox->SetVisibility(ESlateVisibility::Collapsed);
}

void UUKPauseMenuWidget::OnSettingsBack()
{
	ResetSettingsPanel();
}

void UUKPauseMenuWidget::OnQuitToMenu()
{
	if (UUKGameInstance* GI = Cast<UUKGameInstance>(GetGameInstance()))
	{
		GI->Persist();
	}

	// ShowMainMenu сам закрывает паузу и восстанавливает курсор.
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->ShowMainMenu();
	}
}
