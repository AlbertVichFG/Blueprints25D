
#include "ManMenuWidget.h"

#include "MyGameInstanceCPP.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/PlayerController.h"

void UManMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (IsValid(play1Button))
        play1Button->OnClicked.AddUniqueDynamic(
            this, &UManMenuWidget::Play1ButtonClicked);
    else
        UE_LOG(LogTemp, Error,
            TEXT("MAIN MENU: play1Button no esta vinculat."));

    if (IsValid(play2Button))
        play2Button->OnClicked.AddUniqueDynamic(
            this, &UManMenuWidget::Play2ButtonClicked);
    else
        UE_LOG(LogTemp, Error,
            TEXT("MAIN MENU: play2Button no esta vinculat."));

    if (IsValid(exitButton))
        exitButton->OnClicked.AddUniqueDynamic(
            this, &UManMenuWidget::ExitButtonClicked);
    else
        UE_LOG(LogTemp, Error,
            TEXT("MAIN MENU: exitButton no esta vinculat."));

    if (APlayerController* playerController = GetOwningPlayer())
    {
        FInputModeUIOnly inputMode;
        inputMode.SetWidgetToFocus(TakeWidget());
        inputMode.SetLockMouseToViewportBehavior(
            EMouseLockMode::DoNotLock);

        playerController->SetInputMode(inputMode);
        playerController->bShowMouseCursor = true;
    }
}

void UManMenuWidget::Play1ButtonClicked()
{
    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
    {
        GameInstance->PrepareNewGame();
    }

    UGameplayStatics::OpenLevel(this, FName(TEXT("PlayGame")));
}

void UManMenuWidget::Play2ButtonClicked()
{
    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
    {
        GameInstance->PrepareNewGame();
    }

    UGameplayStatics::OpenLevel(this, FName(TEXT("Lvl2")));
}

void UManMenuWidget::ExitButtonClicked()
{
    APlayerController* playerController = GetOwningPlayer();

    UKismetSystemLibrary::QuitGame(
        this,
        playerController,
        EQuitPreference::Quit,
        false
    );
}
