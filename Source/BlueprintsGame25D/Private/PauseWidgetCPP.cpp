
#include "PauseWidgetCPP.h"

#include "GameOverWidgetCPP.h"
#include "MyGameInstanceCPP.h"

#include "Components/Button.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UObject/ConstructorHelpers.h"

UPauseWidgetCPP::UPauseWidgetCPP(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    static ConstructorHelpers::FClassFinder<UGameOverWidgetCPP> GameOverBPClass(
        TEXT("/Game/UI/GameOverWidgetCPP")
    );

    if (GameOverBPClass.Succeeded())
    {
        gameOverWidgetClass = GameOverBPClass.Class;
    }
    else
    {
        UE_LOG(LogTemp, Error,
            TEXT("No s'ha trobat GameOverWidgetCPP"));
    }
}

void UPauseWidgetCPP::NativeConstruct()
{
    Super::NativeConstruct();

    if (IsValid(Btn_Resume))
        Btn_Resume->OnClicked.AddUniqueDynamic(
            this, &UPauseWidgetCPP::ResumeGame);

    if (IsValid(Btn_Restart))
        Btn_Restart->OnClicked.AddUniqueDynamic(
            this, &UPauseWidgetCPP::RestartLevel);

    if (IsValid(Btn_MainMenu))
        Btn_MainMenu->OnClicked.AddUniqueDynamic(
            this, &UPauseWidgetCPP::ReturnToMainMenu);

    if (IsValid(Btn_Exit))
        Btn_Exit->OnClicked.AddUniqueDynamic(
            this, &UPauseWidgetCPP::ExitGame);

    // PAUSAR MUSICA QUAN S'OBRE EL MENU
    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
    {
        GameInstance->PauseBackgroundMusic();
    }
}

void UPauseWidgetCPP::ResumeGame()
{
    APlayerController* PC = GetOwningPlayer();

    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
        GameInstance->ResumeBackgroundMusic();

    UGameplayStatics::SetGamePaused(GetWorld(), false);
    RemoveFromParent();

    if (IsValid(PC))
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}

void UPauseWidgetCPP::RestartLevel()
{
    UMyGameInstanceCPP* GameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(GameInstance))
    {
        GameInstance->PrepareNewGame();
    }

    UGameplayStatics::SetGamePaused(GetWorld(), false);

    FString LevelName =
        UGameplayStatics::GetCurrentLevelName(this, true);

    UGameplayStatics::OpenLevel(this, FName(*LevelName));
}

void UPauseWidgetCPP::ReturnToMainMenu()
{
    APlayerController* PC = GetOwningPlayer();

    if (!IsValid(gameOverWidgetClass))
    {
        UE_LOG(LogTemp, Error,
            TEXT("No s'ha trobat GameOverWidgetCPP"));
        return;
    }

    UGameOverWidgetCPP* GameOverWidget =
        CreateWidget<UGameOverWidgetCPP>(PC, gameOverWidgetClass);

    if (IsValid(GameOverWidget))
    {
        RemoveFromParent();

        GameOverWidget->AddToViewport();

        if (IsValid(PC))
        {
            PC->bShowMouseCursor = true;
            PC->SetInputMode(FInputModeUIOnly());
        }
    }
}

void UPauseWidgetCPP::ExitGame()
{
    APlayerController* PC = GetOwningPlayer();

    UGameplayStatics::SetGamePaused(GetWorld(), false);

    UKismetSystemLibrary::QuitGame(
        this,
        PC,
        EQuitPreference::Quit,
        false
    );
}
