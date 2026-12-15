
#include "MyLevel1CPP.h"

#include "EngineUtils.h"
#include "Components/BoxComponent.h"
#include "MyCharacterCP.h"
#include "WinWidgetCPP.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

void AMyLevel1CPP::BeginPlay()
{
    Super::BeginPlay();

    // Trobar l'actor de la meta mitjançant l'etiqueta Meta.
    for (TActorIterator<AActor> actorIterator(GetWorld());
         actorIterator;
         ++actorIterator)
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
        winTrigger->OnComponentBeginOverlap.AddUniqueDynamic(
            this,
            &AMyLevel1CPP::Win
        );

        winTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        winTrigger->SetGenerateOverlapEvents(true);
        winTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
        winTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

        UE_LOG(LogTemp, Warning, TEXT("WIN: Meta trobada i vinculada."));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("WIN: No s'ha trobat cap BoxComponent amb tag Meta."));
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

    APlayerController* playerController =
        UGameplayStatics::GetPlayerController(this, 0);

    if (!IsValid(playerController))
        return;

    bHasWon = true;

    const FString currentLevel =
        UGameplayStatics::GetCurrentLevelName(this, true);

    const bool hasNextLevel = currentLevel.Equals(
        TEXT("PlayGame"),
        ESearchCase::IgnoreCase
    );

    UClass* WinWidgetClass = LoadClass<UWinWidgetCPP>(
      nullptr,
      TEXT("/Game/UI/WinWidgetBP.WinWidgetBP_C")
  );

    if (!IsValid(WinWidgetClass))
    {
        UE_LOG(LogTemp, Error, TEXT("WIN: No s'ha trobat WinWidgetBP."));
        bHasWon = false;
        return;
    }

    winWidget = CreateWidget<UWinWidgetCPP>(
        playerController,
        WinWidgetClass
    );

    if (!IsValid(winWidget))
    {
        UE_LOG(LogTemp, Error, TEXT("WIN: No s'ha pogut crear el widget."));
        bHasWon = false;
        return;
    }

    winWidget->ConfigureWinWidget(
        hasNextLevel,
        nextLevelName,
        mainMenuName
    );

    winWidget->AddToViewport(100);

    FInputModeUIOnly inputMode;
    inputMode.SetWidgetToFocus(winWidget->TakeWidget());
    inputMode.SetLockMouseToViewportBehavior(
        EMouseLockMode::DoNotLock
    );

    playerController->SetInputMode(inputMode);
    playerController->bShowMouseCursor = true;

    UGameplayStatics::SetGamePaused(this, true);

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("WIN: Pantalla oberta. Nivell actual: %s"),
        *currentLevel
    );
}
