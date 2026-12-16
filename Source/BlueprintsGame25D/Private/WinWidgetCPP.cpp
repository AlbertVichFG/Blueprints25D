
#include "WinWidgetCPP.h"

#include "MyGameInstanceCPP.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UWinWidgetCPP::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    if (IsValid(nextLevelButon))
    {
        nextLevelButon->OnClicked.AddUniqueDynamic(
            this,
            &UWinWidgetCPP::OnNextLevelClicked
        );
    }

    if (IsValid(mainMenuButon))
    {
        mainMenuButon->OnClicked.AddUniqueDynamic(
            this,
            &UWinWidgetCPP::OnMainMenuClicked
        );
    }
}

void UWinWidgetCPP::ConfigureWinWidget(
    bool hasNextLevel,
    FName nextLevel,
    FName mainMenu)
{
    bHasNextLevel = hasNextLevel;
    nextLevelName = nextLevel;
    mainMenuName = mainMenu;

    if (IsValid(nextLevelButon))
    {
        nextLevelButon->SetVisibility(
            bHasNextLevel
            ? ESlateVisibility::Visible
            : ESlateVisibility::Collapsed
        );
    }
}

void UWinWidgetCPP::OnNextLevelClicked()
{
    if (!bHasNextLevel || nextLevelName.IsNone())
        return;

    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
    {
        GameInstance->PrepareNextLevel(true);
    }

    ReturnToGameInput();

    UGameplayStatics::OpenLevel(this, nextLevelName);
}

void UWinWidgetCPP::OnMainMenuClicked()
{
    if (mainMenuName.IsNone())
        return;

    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
    {
        GameInstance->PrepareNextLevel(false);
    }

    ReturnToGameInput();

    UGameplayStatics::OpenLevel(this, mainMenuName);
}

void UWinWidgetCPP::ReturnToGameInput()
{
    UGameplayStatics::SetGamePaused(this, false);

    APlayerController* playerController = GetOwningPlayer();

    if (IsValid(playerController))
    {
        FInputModeGameOnly inputMode;

        playerController->SetInputMode(inputMode);
        playerController->bShowMouseCursor = false;
    }
}
