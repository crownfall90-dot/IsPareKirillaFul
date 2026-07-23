// Copyright Uncle Kirill.
// Порт Core/Wallet.cs → UGameInstanceSubsystem.
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UKWalletSubsystem.generated.h"

UCLASS()
class UNCLEKIRILL_API UUKWalletSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "UncleKirill|Wallet")
	int32 Money = 0;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Wallet")
	void SetMoney(int32 Amount, bool bNotify = false);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Wallet")
	void Add(int32 Amount, const FString& Reason = TEXT(""));

	/** false если не хватает денег. */
	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Wallet")
	bool Spend(int32 Amount, const FString& Reason = TEXT(""));

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Wallet", meta = (WorldContext = "WorldContextObject"))
	static UUKWalletSubsystem* Get(const UObject* WorldContextObject);
};
