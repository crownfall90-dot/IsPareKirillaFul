// Copyright Uncle Kirill.
// Сессия игры: владелец CharacterStats + сохранение/загрузка.
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "UKGameInstance.generated.h"

class UUKCharacterStats;

UCLASS()
class UNCLEKIRILL_API UUKGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	UPROPERTY(BlueprintReadOnly, Category = "UncleKirill")
	TObjectPtr<UUKCharacterStats> CharacterStats;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill")
	UUKCharacterStats* GetOrCreateCharacterStats();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Save")
	bool Persist();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Save")
	bool LoadPersisted();

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Save")
	bool HasSave() const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Save")
	void StartNewGame();

private:
	void ApplyFullscreenSettings();
};
