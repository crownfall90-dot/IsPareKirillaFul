// Copyright Uncle Kirill.
// Фон меню: статичный PNG или MP4.
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UKMenuMediaBackdrop.generated.h"

class UMediaPlayer;
class UMediaTexture;
class UFileMediaSource;
class UTexture2D;
class UImage;

UCLASS()
class UNCLEKIRILL_API UUKMenuMediaBackdrop : public UObject
{
	GENERATED_BODY()

public:
	/** Relative to Content/, e.g. "Movies/UI/MainMenu_Still.png" or ".mp4" */
	bool Start(UObject* Outer, UImage* TargetImage, const FString& RelativeContentPath, bool bLoop = true);
	void Stop();

private:
	bool StartStaticImage(UObject* Outer, UImage* TargetImage, const FString& AbsPath);
	bool StartVideo(UObject* Outer, UImage* TargetImage, const FString& AbsPath, bool bLoop);

	UPROPERTY() TObjectPtr<UMediaPlayer> MediaPlayer;
	UPROPERTY() TObjectPtr<UMediaTexture> MediaTexture;
	UPROPERTY() TObjectPtr<UFileMediaSource> MediaSource;
	UPROPERTY() TObjectPtr<UTexture2D> StaticTexture;
};
