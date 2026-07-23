// Copyright IsPareKirillaFul.
#include "UKRuntimeHudWidget.h"
#include "UKCharacterStats.h"
#include "UKGameInstance.h"
#include "UKWalletSubsystem.h"
#include "UKGameEventsSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Styling/CoreStyle.h"

TSharedRef<SWidget> UUKRuntimeHudWidget::RebuildWidget()
{
	if (!WidgetTree->RootWidget)
	{
		UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("HudRoot"));
		WidgetTree->RootWidget = Root;

		auto MakeLabel = [&](const TCHAR* Name, const FString& Text, FVector2D Pos, int32 Size) -> UTextBlock*
		{
			UTextBlock* T = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
			T->SetText(FText::FromString(Text));
			T->SetColorAndOpacity(FLinearColor(0.95f, 0.93f, 0.88f, 0.95f));
			T->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), Size));
			T->SetShadowOffset(FVector2D(1.f, 1.f));
			T->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.7f));
			if (UCanvasPanelSlot* S = Root->AddChildToCanvas(T))
			{
				S->SetAutoSize(true);
				S->SetPosition(Pos);
				S->SetAnchors(FAnchors(0.f, 0.f));
				S->SetAlignment(FVector2D(0.f, 0.f));
			}
			return T;
		};

		VitalsText = MakeLabel(TEXT("Vitals"), TEXT("HP —  MP —"), FVector2D(28.f, 24.f), 18);
		MoneyText = MakeLabel(TEXT("Money"), TEXT("₽ 0"), FVector2D(28.f, 52.f), 16);
		ObjectiveText = MakeLabel(TEXT("Objective"), TEXT(""), FVector2D(28.f, 84.f), 15);
		MessageText = MakeLabel(TEXT("Message"), TEXT(""), FVector2D(28.f, 120.f), 16);
	}

	return Super::RebuildWidget();
}

void UUKRuntimeHudWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (UUKGameInstance* GI = Cast<UUKGameInstance>(GetGameInstance()))
	{
		if (UUKCharacterStats* Stats = GI->GetOrCreateCharacterStats())
		{
			CachedHP = Stats->CurrentHP;
			CachedMaxHP = Stats->MaxHP;
			CachedMP = Stats->CurrentMP;
			CachedMaxMP = Stats->MaxMP;
		}
		if (UUKWalletSubsystem* W = GI->GetSubsystem<UUKWalletSubsystem>())
		{
			OnMoneyChangedUI(W->Money);
		}
	}
	RefreshVitalsText();

	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->OnObjectiveText.AddDynamic(this, &UUKRuntimeHudWidget::HandleObjective);
		if (!UI->LastObjective.IsEmpty())
		{
			HandleObjective(UI->LastObjective);
		}
		if (!UI->LastHudMessage.IsEmpty() && MessageText)
		{
			MessageText->SetText(FText::FromString(UI->LastHudMessage));
		}
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UUKRuntimeHudWidget::NativeDestruct()
{
	if (UUKUISubsystem* UI = UUKUISubsystem::Get(this))
	{
		UI->OnObjectiveText.RemoveDynamic(this, &UUKRuntimeHudWidget::HandleObjective);
	}
	Super::NativeDestruct();
}

void UUKRuntimeHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (MessageTimeLeft > 0.f)
	{
		MessageTimeLeft -= InDeltaTime;
		if (MessageText)
		{
			const float Alpha = FMath::Clamp(MessageTimeLeft / 0.6f, 0.f, 1.f);
			MessageText->SetRenderOpacity(Alpha);
			if (MessageTimeLeft <= 0.f)
			{
				MessageText->SetText(FText::GetEmpty());
				MessageText->SetRenderOpacity(1.f);
			}
		}
	}
}

void UUKRuntimeHudWidget::RefreshVitalsText()
{
	if (VitalsText)
	{
		VitalsText->SetText(FText::FromString(
			FString::Printf(TEXT("HP %d/%d   MP %d/%d"), CachedHP, CachedMaxHP, CachedMP, CachedMaxMP)));
	}
}

void UUKRuntimeHudWidget::HandleObjective(const FString& Text)
{
	if (ObjectiveText) ObjectiveText->SetText(FText::FromString(Text));
}

void UUKRuntimeHudWidget::OnHudMessageReceived_Implementation(const FString& Message)
{
	if (MessageText)
	{
		MessageText->SetText(FText::FromString(Message));
		MessageText->SetRenderOpacity(1.f);
	}
	MessageTimeLeft = 4.5f;
}

void UUKRuntimeHudWidget::OnVitalsChanged_Implementation(int32 HP, int32 MaxHP, int32 MP, int32 MaxMP)
{
	CachedHP = HP;
	CachedMaxHP = MaxHP;
	CachedMP = MP;
	CachedMaxMP = MaxMP;
	RefreshVitalsText();
}

void UUKRuntimeHudWidget::OnMoneyChangedUI_Implementation(int32 Money)
{
	if (MoneyText)
	{
		MoneyText->SetText(FText::FromString(FString::Printf(TEXT("₽ %d"), Money)));
	}
}
