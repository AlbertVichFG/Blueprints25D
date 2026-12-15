#include "MainMenuGameModeCPP.h"
#include "ManMenuWidget.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AMainMenuGameModeCPP::AMainMenuGameModeCPP()
{
	static ConstructorHelpers::FClassFinder<UManMenuWidget> MenuBP(
		TEXT("/Game/UI/MainMenuCPP")
	);

	if (MenuBP.Succeeded())
	{
		DefaultPawnClass = nullptr;
	}
}

void AMainMenuGameModeCPP::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();

	if (!IsValid(PC))
	{
		UE_LOG(LogTemp, Error, TEXT("MAIN MENU: PlayerController no trobat"));
		return;
	}

	static UClass* MenuClass = LoadClass<UManMenuWidget>(
		nullptr,
		TEXT("/Game/UI/MainMenuCPP.MainMenuCPP_C")
	);

	if (!IsValid(MenuClass))
	{
		UE_LOG(LogTemp, Error, TEXT("MAIN MENU: MainMenuCPP no trobat"));
		return;
	}

	mainMenuWidget = CreateWidget<UManMenuWidget>(PC, MenuClass);

	if (IsValid(mainMenuWidget))
	{
		mainMenuWidget->AddToViewport();

		PC->bShowMouseCursor = true;
		PC->SetInputMode(FInputModeUIOnly());

		UE_LOG(LogTemp, Warning, TEXT("MAIN MENU: Widget creat correctament"));
	}
}