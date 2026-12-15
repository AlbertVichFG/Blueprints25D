
#include "MyUserWidget.h"
#include "MyGameInstanceCPP.h"

void UMyUserWidget::UpdateLifeBar()
{
	UMyGameInstanceCPP* gameInstance =
		Cast<UMyGameInstanceCPP>(GetGameInstance());

	if (IsValid(gameInstance) && IsValid(LifeBar))
	{
		float percent = gameInstance->life / gameInstance->maxLife;
		LifeBar->SetPercent(percent);
	}
}

void UMyUserWidget::UpdateCoinsText()
{
	if (!IsValid(coinsTexta))
	{
		UE_LOG(LogTemp, Error, TEXT("COINSTEXT ES NULL"));
		return;
	}

	UMyGameInstanceCPP* gameInstance =
		Cast<UMyGameInstanceCPP>(GetGameInstance());

	if (IsValid(gameInstance))
	{
		coinsTexta->SetText(
			FText::AsNumber(gameInstance->coleccionable)
		);
	}
}


void UMyUserWidget::UpdateDeathText()
{
	UMyGameInstanceCPP* gameInstance =
		Cast<UMyGameInstanceCPP>(GetGameInstance());

	if (IsValid(gameInstance) && IsValid(deathTexta))
	{
		deathTexta->SetText(
			FText::FromString(
				FString::Printf(
					TEXT("Deaths: %d"),
					gameInstance->deathCounter
				)
			)
		);
	}
}

