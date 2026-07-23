// Copyright Uncle Kirill.
#include "UKMenuMediaBackdrop.h"
#include "MediaPlayer.h"
#include "MediaTexture.h"
#include "FileMediaSource.h"
#include "Components/Image.h"
#include "Engine/Texture2D.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "Modules/ModuleManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UncleKirill.h"

bool UUKMenuMediaBackdrop::Start(UObject* Outer, UImage* TargetImage, const FString& RelativeContentPath, bool bLoop)
{
	if (!Outer || !TargetImage || RelativeContentPath.IsEmpty())
	{
		return false;
	}

	Stop();

	const FString AbsPath = FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir() / RelativeContentPath);
	if (!FPaths::FileExists(AbsPath))
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Menu media missing: %s"), *AbsPath);
		return false;
	}

	const FString Ext = FPaths::GetExtension(AbsPath).ToLower();
	if (Ext == TEXT("png") || Ext == TEXT("jpg") || Ext == TEXT("jpeg"))
	{
		return StartStaticImage(Outer, TargetImage, AbsPath);
	}
	return StartVideo(Outer, TargetImage, AbsPath, bLoop);
}

bool UUKMenuMediaBackdrop::StartStaticImage(UObject* Outer, UImage* TargetImage, const FString& AbsPath)
{
	TArray64<uint8> FileData;
	if (!FFileHelper::LoadFileToArray(FileData, *AbsPath) || FileData.Num() == 0)
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Failed to read still image: %s"), *AbsPath);
		return false;
	}

	IImageWrapperModule& ImageWrapperModule = FModuleManager::LoadModuleChecked<IImageWrapperModule>(TEXT("ImageWrapper"));
	const EImageFormat Format = AbsPath.EndsWith(TEXT(".jpg")) || AbsPath.EndsWith(TEXT(".jpeg"))
		? EImageFormat::JPEG
		: EImageFormat::PNG;
	TSharedPtr<IImageWrapper> Wrapper = ImageWrapperModule.CreateImageWrapper(Format);
	if (!Wrapper.IsValid() || !Wrapper->SetCompressed(FileData.GetData(), FileData.Num()))
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Failed to decode still image: %s"), *AbsPath);
		return false;
	}

	TArray64<uint8> RawBGRA;
	if (!Wrapper->GetRaw(ERGBFormat::BGRA, 8, RawBGRA))
	{
		UE_LOG(LogUncleKirill, Warning, TEXT("Failed to get raw pixels: %s"), *AbsPath);
		return false;
	}

	const int32 W = Wrapper->GetWidth();
	const int32 H = Wrapper->GetHeight();
	StaticTexture = UTexture2D::CreateTransient(W, H, PF_B8G8R8A8);
	if (!StaticTexture)
	{
		return false;
	}

	StaticTexture->CompressionSettings = TC_Default;
	StaticTexture->SRGB = true;
	StaticTexture->NeverStream = true;

	void* MipData = StaticTexture->GetPlatformData()->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
	FMemory::Memcpy(MipData, RawBGRA.GetData(), RawBGRA.Num());
	StaticTexture->GetPlatformData()->Mips[0].BulkData.Unlock();
	StaticTexture->UpdateResource();

	FSlateBrush Brush;
	Brush.DrawAs = ESlateBrushDrawType::Image;
	Brush.Tiling = ESlateBrushTileType::NoTile;
	Brush.ImageSize = FVector2D(static_cast<float>(W), static_cast<float>(H));
	Brush.SetResourceObject(StaticTexture);
	TargetImage->SetBrush(Brush);
	TargetImage->SetColorAndOpacity(FLinearColor::White);
	TargetImage->SetDesiredSizeOverride(FVector2D(static_cast<float>(W), static_cast<float>(H)));

	UE_LOG(LogUncleKirill, Log, TEXT("Menu still image: %s (%dx%d)"), *AbsPath, W, H);
	return true;
}

bool UUKMenuMediaBackdrop::StartVideo(UObject* Outer, UImage* TargetImage, const FString& AbsPath, bool bLoop)
{
	MediaPlayer = NewObject<UMediaPlayer>(Outer, NAME_None, RF_Transient);
	MediaTexture = NewObject<UMediaTexture>(Outer, NAME_None, RF_Transient);
	MediaSource = NewObject<UFileMediaSource>(Outer, NAME_None, RF_Transient);

	MediaTexture->SetMediaPlayer(MediaPlayer);
	MediaTexture->UpdateResource();

	MediaSource->SetFilePath(AbsPath);
	MediaPlayer->SetLooping(bLoop);
	MediaPlayer->OpenSource(MediaSource);
	MediaPlayer->Play();

	FSlateBrush Brush;
	Brush.DrawAs = ESlateBrushDrawType::Image;
	Brush.Tiling = ESlateBrushTileType::NoTile;
	Brush.ImageSize = FVector2D(1920.f, 1080.f);
	Brush.SetResourceObject(MediaTexture);
	TargetImage->SetBrush(Brush);
	TargetImage->SetColorAndOpacity(FLinearColor::White);
	TargetImage->SetDesiredSizeOverride(FVector2D(1920.f, 1080.f));

	UE_LOG(LogUncleKirill, Log, TEXT("Menu media playing: %s"), *AbsPath);
	return true;
}

void UUKMenuMediaBackdrop::Stop()
{
	if (MediaPlayer)
	{
		MediaPlayer->Close();
	}
	MediaPlayer = nullptr;
	MediaTexture = nullptr;
	MediaSource = nullptr;
	StaticTexture = nullptr;
}
