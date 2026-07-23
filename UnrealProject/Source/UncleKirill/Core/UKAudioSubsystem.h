// Copyright IsPareKirillaFul.
// Фоновая музыка и громкости (runtime WAV из Content/Audio).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UKAudioSubsystem.generated.h"

class UAudioComponent;
class USoundWaveProcedural;

UCLASS()
class UNCLEKIRILL_API UUKAudioSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	static UUKAudioSubsystem* Get(const UObject* WorldContext);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Audio")
	void StartGameplayMusic();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Audio")
	void StopGameplayMusic();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Audio")
	void SetMasterVolume(float In01);

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Audio")
	void SetMusicVolume(float In01);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Audio")
	float GetMasterVolume() const { return MasterVolume; }

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Audio")
	float GetMusicVolume() const { return MusicVolume; }

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Audio")
	void ApplyAudioVolumes();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Settings")
	void SetFullscreenEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Settings")
	bool IsFullscreenEnabled() const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Settings")
	void SetVSyncEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "UncleKirill|Settings")
	bool IsVSyncEnabled() const;

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Settings")
	void SaveUserPrefs();

	UFUNCTION(BlueprintCallable, Category = "UncleKirill|Settings")
	void LoadUserPrefs();

private:
	bool LoadGameplayMusicWav();
	void EnsureMusicComponent();
	void QueueMusicBuffer(USoundWaveProcedural* Wave, int32 SamplesRequired);

	UPROPERTY() TObjectPtr<USoundWaveProcedural> GameplayMusicWave;
	UPROPERTY() TObjectPtr<UAudioComponent> MusicComponent;

	TArray<uint8> MusicPCM;
	int32 MusicSampleRate = 44100;
	int32 MusicNumChannels = 2;

	float MasterVolume = 0.85f;
	float MusicVolume = 0.55f;
	bool bMusicWanted = false;
};
