#include "ManMenuWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/PlayerController.h"

void UManMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(play1Button))
		play1Button->OnClicked.AddUniqueDynamic(this, &UManMenuWidget::Play1ButtonClicked);
	else
		UE_LOG(LogTemp, Error, TEXT("MAIN MENU: play1Button no està vinculat (BindWidget)."));

	if (IsValid(play2Button))
		play2Button->OnClicked.AddUniqueDynamic(this, &UManMenuWidget::Play2ButtonClicked);
	else
		UE_LOG(LogTemp, Error, TEXT("MAIN MENU: play2Button no està vinculat (BindWidget)."));

	if (IsValid(exitButton))
		exitButton->OnClicked.AddUniqueDynamic(this, &UManMenuWidget::ExitButtonClicked);
	else
		UE_LOG(LogTemp, Error, TEXT("MAIN MENU: exitButton no està vinculat (BindWidget)."));

	if (APlayerController* playerController = GetOwningPlayer())
	{
		FInputModeUIOnly inputMode;
		inputMode.SetWidgetToFocus(TakeWidget());
		inputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		playerController->SetInputMode(inputMode);
		playerController->bShowMouseCursor = true;
	}
}

void UManMenuWidget::Play1ButtonClicked()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("PlayGame")));
}

void UManMenuWidget::Play2ButtonClicked()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("Lvl2")));
}

void UManMenuWidget::ExitButtonClicked()
{
	APlayerController* playerController = GetOwningPlayer();
	UKismetSystemLibrary::QuitGame(this, playerController, EQuitPreference::Quit, false);
}
