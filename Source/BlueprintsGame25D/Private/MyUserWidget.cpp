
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
	UMyGameInstanceCPP* gameInstance =
		Cast<UMyGameInstanceCPP>(GetGameInstance());

	if (IsValid(gameInstance) && IsValid(coinsTexta))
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
		// Aquí falta indicar quina variable guarda les morts.
	}
}
