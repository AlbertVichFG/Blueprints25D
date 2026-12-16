
#include "MyGameInstanceCPP.h"

#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/CoreUObjectDelegates.h"
#include "Engine/World.h"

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

    FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(
        this,
        &UMyGameInstanceCPP::HandlePostLoadMap
    );
}

void UMyGameInstanceCPP::OnStart()
{
    Super::OnStart();

    StartBackgroundMusic();
}

void UMyGameInstanceCPP::HandlePostLoadMap(UWorld* LoadedWorld)
{
    if (!IsValid(LoadedWorld))
        return;

    FString MapName = UGameplayStatics::GetCurrentLevelName(
        LoadedWorld,
        true
    );

    UE_LOG(LogTemp, Warning, TEXT("MAPA CARREGAT: %s"), *MapName);

    // RESET D'ESTADÍSTIQUES NOMÉS ALS NIVELLS DE JOC
    if (MapName == TEXT("PlayGame") || MapName == TEXT("Lvl2"))
    {
        if (bPreserveStatsOnNextLevel)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("ESTADISTIQUES CONSERVADES"));

            bPreserveStatsOnNextLevel = false;
        }
        else
        {
            life = maxLife;
            coleccionable = 0;

            UE_LOG(LogTemp, Warning,
                TEXT("ESTADISTIQUES REINICIADES"));
        }
    }

    // REINICIAR MUSICA A CADA CANVI DE MAPA
    RestartBackgroundMusic();
}

void UMyGameInstanceCPP::PrepareNewGame()
{
    bPreserveStatsOnNextLevel = false;

    life = maxLife;
    coleccionable = 0;

    UE_LOG(LogTemp, Warning,
        TEXT("NOVA PARTIDA: VIDA I MONEDES REINICIADES"));
}

void UMyGameInstanceCPP::PrepareNextLevel(bool preserveStats)
{
    bPreserveStatsOnNextLevel = preserveStats;

    UE_LOG(LogTemp, Warning,
        TEXT("SEGUENT NIVELL: CONSERVAR ESTADISTIQUES = %s"),
        preserveStats ? TEXT("TRUE") : TEXT("FALSE"));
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

void UMyGameInstanceCPP::RestartBackgroundMusic()
{
    if (IsValid(backgroundMusicComponent))
    {
        backgroundMusicComponent->Stop();
        backgroundMusicComponent->DestroyComponent();
        backgroundMusicComponent = nullptr;
    }

    StartBackgroundMusic();

    UE_LOG(LogTemp, Warning, TEXT("AUDIO: Musica reiniciada"));
}

void UMyGameInstanceCPP::PauseBackgroundMusic()
{
    if (IsValid(backgroundMusicComponent))
    {
        backgroundMusicComponent->SetPaused(true);
    }
}

void UMyGameInstanceCPP::ResumeBackgroundMusic()
{
    if (IsValid(backgroundMusicComponent))
    {
        backgroundMusicComponent->SetPaused(false);
    }
}

void UMyGameInstanceCPP::SaveCheckpoint(FTransform newTransform)
{
    checkpointTransform = newTransform;
    hasCheckpoint = true;

    UE_LOG(LogTemp, Warning, TEXT("CHECKPOINT GUARDAT"));
}
