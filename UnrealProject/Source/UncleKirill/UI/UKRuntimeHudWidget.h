// Copyright IsPareKirillaFul.
// Минимальный C++ HUD: HP/MP/деньги + сообщения.
#pragma once

#include "CoreMinimal.h"
#include "UKUISubsystem.h"
#include "UKRuntimeHudWidget.generated.h"

class UTextBlock;
class UBorder;

UCLASS()
class UNCLEKIRILL_API UUKRuntimeHudWidget : public UUKHudWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	virtual void OnHudMessageReceived_Implementation(const FString& Message);
	virtual void OnVitalsChanged_Implementation(int32 HP, int32 MaxHP, int32 MP, int32 MaxMP);
	virtual void OnMoneyChangedUI_Implementation(int32 Money);

protected:
	void RefreshVitalsText();

	UFUNCTION() void HandleObjective(const FString& Text);

	UPROPERTY() TObjectPtr<UTextBlock> VitalsText;
	UPROPERTY() TObjectPtr<UTextBlock> MoneyText;
	UPROPERTY() TObjectPtr<UTextBlock> MessageText;
	UPROPERTY() TObjectPtr<UTextBlock> ObjectiveText;

	float MessageTimeLeft = 0.f;
};
