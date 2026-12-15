
#include "GameOverWidgetCPP.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UGameOverWidgetCPP::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(Btn_Continue))
	{
		Btn_Continue->OnClicked.AddUniqueDynamic(
			this,
			&UGameOverWidgetCPP::ContinueToMainMenu
		);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("GAME OVER: Btn_Continue no trobat"));
	}
}

void UGameOverWidgetCPP::ContinueToMainMenu()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);

	UGameplayStatics::OpenLevel(this, FName("MainMenu"));
}
