// Copyright IsPareKirillaFul.
#include "UKTravelWidget.h"
#include "UKLocationSubsystem.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"
#include "InputCoreTypes.h"

TSharedRef<SWidget> UUKTravelWidget::RebuildWidget()
{
	if (!WidgetTree->RootWidget)
	{
		UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Root"));
		WidgetTree->RootWidget = Root;

		UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Panel"));
		Panel->SetBrushColor(FLinearColor(0.05f, 0.04f, 0.03f, 0.92f));
		if (UCanvasPanelSlot* S = Root->AddChildToCanvas(Panel))
		{
			S->SetAnchors(FAnchors(0.5f, 0.5f));
			S->SetAlignment(FVector2D(0.5f, 0.5f));
			S->SetAutoSize(true);
		}

		UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Col"));
		Panel->AddChild(Col);

		TitleText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Title"));
		TitleText->SetText(FText::FromString(TEXT("КУДА ПОЙТИ")));
		TitleText->SetColorAndOpacity(FLinearColor(0.95f, 0.9f, 0.8f));
		TitleText->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 28));
		if (UVerticalBoxSlot* TS = Col->AddChildToVerticalBox(TitleText))
		{
			TS->SetPadding(FMargin(36.f, 28.f, 36.f, 12.f));
			TS->SetHorizontalAlignment(HAlign_Center);
		}

		ListBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("List"));
		if (UVerticalBoxSlot* LS = Col->AddChildToVerticalBox(ListBox))
		{
			LS->SetPadding(FMargin(28.f, 8.f, 28.f, 20.f));
		}

		UTextBlock* AptT = nullptr;
		UTextBlock* LinT = nullptr;
		UTextBlock* KvT = nullptr;
		UTextBlock* EuT = nullptr;
		UTextBlock* CanT = nullptr;
		AptBtn = MakeRow(TEXT("Коммуналка"), TEXT("Квартира Кирилла"), AptT);
		LiniaBtn = MakeRow(TEXT("Линия"), TEXT("Евроопт — большой магазин"), LinT);
		KvartBtn = MakeRow(TEXT("Квартирник"), TEXT("Любимый бар"), KvT);
		EuropaBtn = MakeRow(TEXT("Европа"), TEXT("Ночные потасовки"), EuT);
		CancelBtn = MakeRow(TEXT("Отмена"), TEXT("Esc"), CanT);

		auto Add = [&](UButton* B)
		{
			if (UVerticalBoxSlot* S = ListBox->AddChildToVerticalBox(B))
			{
				S->SetPadding(FMargin(0.f, 8.f));
			}
		};
		Add(AptBtn); Add(LiniaBtn); Add(KvartBtn); Add(EuropaBtn); Add(CancelBtn);
	}
	return Super::RebuildWidget();
}

UButton* UUKTravelWidget::MakeRow(const FString& Title, const FString& Sub, UTextBlock*& OutTitle)
{
	UButton* Btn = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	FButtonStyle Style = Btn->GetStyle();
	Style.Normal.DrawAs = ESlateBrushDrawType::NoDrawType;
	Style.Hovered.DrawAs = ESlateBrushDrawType::NoDrawType;
	Style.Pressed.DrawAs = ESlateBrushDrawType::NoDrawType;
	Btn->SetStyle(Style);

	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Btn->AddChild(Box);

	OutTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	OutTitle->SetText(FText::FromString(Title));
	OutTitle->SetColorAndOpacity(FLinearColor(0.96f, 0.94f, 0.9f));
	OutTitle->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 22));
	Box->AddChildToVerticalBox(OutTitle);

	UTextBlock* SubT = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	SubT->SetText(FText::FromString(Sub));
	SubT->SetColorAndOpacity(FLinearColor(0.7f, 0.55f, 0.35f, 0.85f));
	SubT->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 14));
	Box->AddChildToVerticalBox(SubT);
	return Btn;
}

void UUKTravelWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetIsFocusable(true);
	if (AptBtn) AptBtn->OnClicked.AddDynamic(this, &UUKTravelWidget::OnApartment);
	if (LiniaBtn) LiniaBtn->OnClicked.AddDynamic(this, &UUKTravelWidget::OnLinia);
	if (KvartBtn) KvartBtn->OnClicked.AddDynamic(this, &UUKTravelWidget::OnKvartirnik);
	if (EuropaBtn) EuropaBtn->OnClicked.AddDynamic(this, &UUKTravelWidget::OnEuropa);
	if (CancelBtn) CancelBtn->OnClicked.AddDynamic(this, &UUKTravelWidget::OnCancel);
}

FReply UUKTravelWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		OnCancel();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UUKTravelWidget::RefreshForCurrent(EUKLocationId Current)
{
	CurrentLoc = Current;
	if (AptBtn) AptBtn->SetVisibility(Current == EUKLocationId::Apartment ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	if (LiniaBtn) LiniaBtn->SetVisibility(Current == EUKLocationId::Linia ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	if (KvartBtn) KvartBtn->SetVisibility(Current == EUKLocationId::Kvartirnik ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	if (EuropaBtn) EuropaBtn->SetVisibility(Current == EUKLocationId::Europa ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

void UUKTravelWidget::Travel(EUKLocationId Id)
{
	if (UUKLocationSubsystem* Loc = UUKLocationSubsystem::Get(this))
	{
		Loc->TravelTo(Id);
	}
}

void UUKTravelWidget::OnApartment() { Travel(EUKLocationId::Apartment); }
void UUKTravelWidget::OnLinia() { Travel(EUKLocationId::Linia); }
void UUKTravelWidget::OnKvartirnik() { Travel(EUKLocationId::Kvartirnik); }
void UUKTravelWidget::OnEuropa() { Travel(EUKLocationId::Europa); }
void UUKTravelWidget::OnCancel()
{
	if (UUKLocationSubsystem* Loc = UUKLocationSubsystem::Get(this))
	{
		Loc->HideTravelMenu();
	}
}
