#include "MyLevel1CPP.h"

#include "EngineUtils.h"
#include "Components/BoxComponent.h"
#include "MyCharacterCP.h"
#include "WinWidgetCPP.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

void AMyLevel1CPP::BeginPlay()
{
    Super::BeginPlay();

    // Trobar l'actor de la meta mitjançant l'etiqueta "Meta".
    for (TActorIterator<AActor> actorIterator(GetWorld()); actorIterator; ++actorIterator)
    {
        AActor* actor = *actorIterator;

        if (IsValid(actor) && actor->ActorHasTag(FName(TEXT("Meta"))))
        {
            winTrigger = actor->FindComponentByClass<UBoxComponent>();
            if (IsValid(winTrigger))
                break;
        }
    }

    if (IsValid(winTrigger))
    {
        winTrigger->OnComponentBeginOverlap.AddDynamic(
            this, &AMyLevel1CPP::Win
        );
        UE_LOG(LogTemp, Warning, TEXT("WIN: Meta trobada i vinculada."));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("WIN: No s'ha trobat cap BoxComponent a l'actor amb tag Meta."));
    }
}

void AMyLevel1CPP::Win(
    UPrimitiveComponent* overlapComponent,
    AActor* otherActor,
    UPrimitiveComponent* otherComp,
    int32 bodyIndex,
    bool isSweep,
    const FHitResult& sweepResult)
{
    if (bHasWon || !IsValid(otherActor))
        return;

    AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);
    if (!IsValid(player) || player->death)
        return;

    APlayerController* playerController = UGameplayStatics::GetPlayerController(this, 0);
    if (!IsValid(playerController))
        return;

    bHasWon = true;

    // PlayGame és el nivell 1; Lvl2 és el nivell final.
    const FString currentLevel = UGameplayStatics::GetCurrentLevelName(this, true);
    const bool hasNextLevel = currentLevel.Equals(
        TEXT("PlayGame"), ESearchCase::IgnoreCase
    );

    winWidget = CreateWidget<UWinWidgetCPP>(playerController);
    if (!IsValid(winWidget))
    {
        bHasWon = false;
        UE_LOG(LogTemp, Error, TEXT("WIN: No s'ha pogut crear WinWidgetCPP."));
        return;
    }

    winWidget->ConfigureWinWidget(hasNextLevel, nextLevelName, mainMenuName);
    winWidget->AddToViewport(100);

    FInputModeUIOnly inputMode;
    inputMode.SetWidgetToFocus(winWidget->TakeWidget());
    inputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    playerController->SetInputMode(inputMode);
    playerController->bShowMouseCursor = true;

    UGameplayStatics::SetGamePaused(this, true);

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("WIN: Pantalla de victoria oberta. Nivell actual: %s"),
        *currentLevel
    );
}
