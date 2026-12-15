
#include "MyGameInstanceCPP.h"

#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

UMyGameInstanceCPP::UMyGameInstanceCPP()
{
	static ConstructorHelpers::FObjectFinder<USoundBase> MusicAsset(
		TEXT("/Game/UI/BGMusic.BGMusic")
	);

	if (MusicAsset.Succeeded())
	{
		backgroundMusic = MusicAsset.Object;
	}
}

void UMyGameInstanceCPP::Init()
{
	Super::Init();

	life = maxLife;
}

void UMyGameInstanceCPP::OnStart()
{
	Super::OnStart();

	StartBackgroundMusic();
}

void UMyGameInstanceCPP::StartBackgroundMusic()
{
	if (IsValid(backgroundMusicComponent))
		return;

	if (!IsValid(backgroundMusic))
	{
		UE_LOG(LogTemp, Error, TEXT("AUDIO: BGMusic no trobat"));
		return;
	}

	backgroundMusicComponent = UGameplayStatics::CreateSound2D(
		this,
		backgroundMusic,
		musicVolume,
		0.5f,
		0.0f,
		nullptr,
		true,
		false
	);

	if (IsValid(backgroundMusicComponent))
	{
		backgroundMusicComponent->Play();

		UE_LOG(LogTemp, Warning, TEXT("AUDIO: Musica iniciada"));
	}
}

void UMyGameInstanceCPP::SaveCheckpoint(FTransform newTransform)
{
	checkpointTransform = newTransform;
	hasCheckpoint = true;

	UE_LOG(LogTemp, Warning, TEXT("CHECKPOINT GUARDAT"));
}
