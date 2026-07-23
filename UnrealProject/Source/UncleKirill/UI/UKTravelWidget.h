// Copyright IsPareKirillaFul.
// Меню выбора локации у двери выхода.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UKLocationTypes.h"
#include "UKTravelWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;

UCLASS()
class UNCLEKIRILL_API UUKTravelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	void RefreshForCurrent(EUKLocationId Current);

protected:
	UFUNCTION() void OnApartment();
	UFUNCTION() void OnLinia();
	UFUNCTION() void OnKvartirnik();
	UFUNCTION() void OnEuropa();
	UFUNCTION() void OnCancel();

	UButton* MakeRow(const FString& Title, const FString& Sub, UTextBlock*& OutTitle);
	void Travel(EUKLocationId Id);

	UPROPERTY() TObjectPtr<UVerticalBox> ListBox;
	UPROPERTY() TObjectPtr<UButton> AptBtn;
	UPROPERTY() TObjectPtr<UButton> LiniaBtn;
	UPROPERTY() TObjectPtr<UButton> KvartBtn;
	UPROPERTY() TObjectPtr<UButton> EuropaBtn;
	UPROPERTY() TObjectPtr<UButton> CancelBtn;
	UPROPERTY() TObjectPtr<UTextBlock> TitleText;

	EUKLocationId CurrentLoc = EUKLocationId::Apartment;
};
