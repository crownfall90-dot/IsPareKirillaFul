// Copyright IsPareKirillaFul.
#include "UKAudioSubsystem.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameUserSettings.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UncleKirill.h"

namespace UKAudioPriv
{
	static const TCHAR* PrefsSection = TEXT("/Script/UncleKirill.AudioPrefs");

	static bool ParseWavPCM(const TArray<uint8>& File, TArray<uint8>& OutPCM, int32& OutSampleRate, int32& OutChannels)
	{
		if (File.Num() < 44) return false;
		if (FMemory::Memcmp(File.GetData(), "RIFF", 4) != 0) return false;
		if (FMemory::Memcmp(File.GetData() + 8, "WAVE", 4) != 0) return false;

		int32 Offset = 12;
		int16 AudioFormat = 1;
		int16 NumChannels = 2;
		int32 SampleRate = 44100;
		int16 BitsPerSample = 16;
		const uint8* DataPtr = nullptr;
		int32 DataSize = 0;

		while (Offset + 8 <= File.Num())
		{
			const char* ChunkId = reinterpret_cast<const char*>(File.GetData() + Offset);
			const int32 ChunkSize = *reinterpret_cast<const int32*>(File.GetData() + Offset + 4);
			Offset += 8;
			if (ChunkSize < 0 || Offset + ChunkSize > File.Num()) break;

			if (FMemory::Memcmp(ChunkId, "fmt ", 4) == 0 && ChunkSize >= 16)
			{
				AudioFormat = *reinterpret_cast<const int16*>(File.GetData() + Offset);
				NumChannels = *reinterpret_cast<const int16*>(File.GetData() + Offset + 2);
				SampleRate = *reinterpret_cast<const int32*>(File.GetData() + Offset + 4);
				BitsPerSample = *reinterpret_cast<const int16*>(File.GetData() + Offset + 14);
			}
			else if (FMemory::Memcmp(ChunkId, "data", 4) == 0)
			{
				DataPtr = File.GetData() + Offset;
				DataSize = ChunkSize;
				break;
			}
			Offset += ChunkSize + (ChunkSize & 1);
		}

		if (!DataPtr || DataSize <= 0 || AudioFormat != 1 || BitsPerSample != 16)
		{
			return false;
		}

		OutSampleRate = SampleRate;
		OutChannels = NumChannels;
		OutPCM.SetNumUninitialized(DataSize);
		FMemory::Memcpy(OutPCM.GetData(), DataPtr, DataSize);
		return true;
	}
}

void UUKAudioSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadUserPrefs();
	ApplyAudioVolumes();
}

void UUKAudioSubsystem::Deinitialize()
{
	StopGameplayMusic();
	MusicComponent = nullptr;
	GameplayMusicWave = nullptr;
	MusicPCM.Reset();
	Super::Deinitialize();
}

UUKAudioSubsystem* UUKAudioSubsystem::Get(const UObject* WorldContext)
{
	if (!WorldContext) return nullptr;
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	const UGameInstance* GI = World ? World->GetGameInstance() : Cast<UGameInstance>(WorldContext);
	return GI ? GI->GetSubsystem<UUKAudioSubsystem>() : nullptr;
}

bool UUKAudioSubsystem::LoadGameplayMusicWav()
{
	if (MusicPCM.Num() > 0 && GameplayMusicWave) return true;

	// Приоритет: Кис-кис — Кирилл, затем запасной ambient.
	const TArray<FString> Candidates = {
		TEXT("Audio/Music/KisKis_Kirill.wav"),
		TEXT("Audio/Music/Gameplay_Ambient.wav"),
	};

	FString AbsPath;
	TArray<uint8> FileData;
	for (const FString& Rel : Candidates)
	{
		AbsPath = FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir() / Rel);
		if (FFileHelper::LoadFileToArray(FileData, *AbsPath) && FileData.Num() > 0)
		{
			break;
		}
		FileData.Reset();
	}
	if (FileData.Num() == 0)
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Music WAV missing (tried KisKis_Kirill / Gameplay_Ambient)"));
		return false;
	}

	if (!UKAudioPriv::ParseWavPCM(FileData, MusicPCM, MusicSampleRate, MusicNumChannels))
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Music WAV parse failed: %s"), *AbsPath);
		return false;
	}

	GameplayMusicWave = NewObject<USoundWaveProcedural>(this, NAME_None, RF_Transient);
	GameplayMusicWave->SetSampleRate(MusicSampleRate);
	GameplayMusicWave->NumChannels = MusicNumChannels;
	GameplayMusicWave->bLooping = true;
	GameplayMusicWave->SoundGroup = SOUNDGROUP_Music;
	GameplayMusicWave->Volume = 1.f;
	GameplayMusicWave->Duration = INDEFINITELY_LOOPING_DURATION;
	GameplayMusicWave->OnSoundWaveProceduralUnderflow.BindUObject(this, &UUKAudioSubsystem::QueueMusicBuffer);

	QueueMusicBuffer(GameplayMusicWave, MusicSampleRate * MusicNumChannels);
	UE_LOG(LogUncleKirill, Log, TEXT("Music ready: %s"), *AbsPath);
	return true;
}

void UUKAudioSubsystem::QueueMusicBuffer(USoundWaveProcedural* Wave, int32 SamplesRequired)
{
	if (!Wave || MusicPCM.Num() == 0) return;

	const int32 BytesPerSample = 2;
	int32 BytesNeeded = SamplesRequired * BytesPerSample;
	if (BytesNeeded <= 0)
	{
		BytesNeeded = MusicPCM.Num();
	}

	// Докидываем полные копии лупа, пока не хватит буфера.
	while (BytesNeeded > 0)
	{
		const int32 Chunk = FMath::Min(BytesNeeded, MusicPCM.Num());
		Wave->QueueAudio(MusicPCM.GetData(), Chunk);
		BytesNeeded -= Chunk;
	}
}

void UUKAudioSubsystem::EnsureMusicComponent()
{
	if (MusicComponent && IsValid(MusicComponent)) return;
	UWorld* World = GetWorld();
	if (!World) return;
	if (!LoadGameplayMusicWav() || !GameplayMusicWave) return;

	MusicComponent = UGameplayStatics::SpawnSound2D(
		World,
		GameplayMusicWave,
		FMath::Clamp(MasterVolume * MusicVolume, 0.f, 1.f),
		1.f,
		0.f,
		nullptr,
		true,
		false);
	if (MusicComponent)
	{
		MusicComponent->bIsUISound = true;
		MusicComponent->bAllowSpatialization = false;
	}
}

void UUKAudioSubsystem::StartGameplayMusic()
{
	bMusicWanted = true;
	EnsureMusicComponent();
	if (MusicComponent)
	{
		MusicComponent->SetVolumeMultiplier(FMath::Clamp(MasterVolume * MusicVolume, 0.f, 1.f));
		if (!MusicComponent->IsPlaying())
		{
			MusicComponent->Play();
		}
	}
}

void UUKAudioSubsystem::StopGameplayMusic()
{
	bMusicWanted = false;
	if (MusicComponent)
	{
		MusicComponent->Stop();
	}
}

void UUKAudioSubsystem::SetMasterVolume(float In01)
{
	MasterVolume = FMath::Clamp(In01, 0.f, 1.f);
	ApplyAudioVolumes();
}

void UUKAudioSubsystem::SetMusicVolume(float In01)
{
	MusicVolume = FMath::Clamp(In01, 0.f, 1.f);
	ApplyAudioVolumes();
}

void UUKAudioSubsystem::ApplyAudioVolumes()
{
	if (MusicComponent)
	{
		MusicComponent->SetVolumeMultiplier(FMath::Clamp(MasterVolume * MusicVolume, 0.f, 1.f));
	}
}

void UUKAudioSubsystem::SetFullscreenEnabled(bool bEnabled)
{
	if (GIsEditor || !GEngine) return;
	if (UGameUserSettings* S = GEngine->GetGameUserSettings())
	{
		S->SetFullscreenMode(bEnabled ? EWindowMode::Fullscreen : EWindowMode::Windowed);
		if (bEnabled)
		{
			const FIntPoint Desktop = S->GetDesktopResolution();
			if (Desktop.X > 0 && Desktop.Y > 0)
			{
				S->SetScreenResolution(Desktop);
			}
		}
		S->ApplySettings(false);
	}
}

bool UUKAudioSubsystem::IsFullscreenEnabled() const
{
	if (!GEngine) return true;
	if (UGameUserSettings* S = GEngine->GetGameUserSettings())
	{
		return S->GetFullscreenMode() != EWindowMode::Windowed;
	}
	return true;
}

void UUKAudioSubsystem::SetVSyncEnabled(bool bEnabled)
{
	if (!GEngine) return;
	if (UGameUserSettings* S = GEngine->GetGameUserSettings())
	{
		S->SetVSyncEnabled(bEnabled);
		S->ApplySettings(false);
	}
}

bool UUKAudioSubsystem::IsVSyncEnabled() const
{
	if (!GEngine) return true;
	if (UGameUserSettings* S = GEngine->GetGameUserSettings())
	{
		return S->IsVSyncEnabled();
	}
	return true;
}

void UUKAudioSubsystem::SaveUserPrefs()
{
	GConfig->SetFloat(UKAudioPriv::PrefsSection, TEXT("MasterVolume"), MasterVolume, GGameIni);
	GConfig->SetFloat(UKAudioPriv::PrefsSection, TEXT("MusicVolume"), MusicVolume, GGameIni);
	GConfig->Flush(false, GGameIni);
}

void UUKAudioSubsystem::LoadUserPrefs()
{
	float M = MasterVolume;
	float Mu = MusicVolume;
	GConfig->GetFloat(UKAudioPriv::PrefsSection, TEXT("MasterVolume"), M, GGameIni);
	GConfig->GetFloat(UKAudioPriv::PrefsSection, TEXT("MusicVolume"), Mu, GGameIni);
	MasterVolume = FMath::Clamp(M, 0.f, 1.f);
	MusicVolume = FMath::Clamp(Mu, 0.f, 1.f);
}
