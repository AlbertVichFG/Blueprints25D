// Fill out your copyright notice in the Description page of Project Settings.


#include "MyUserWidget.h"

#include "MyGameInstanceCPP.h"

void UMyUserWidget::UpdateLifeBar()
{
	UMyGameInstanceCPP* gameInstance = Cast<UMyGameInstanceCPP>(GetGameInstance());
	
	if (IsValid(gameInstance))
	{
		float percent = gameInstance->life/gameInstance->maxLife;
	
		LifeBar->SetPercent(percent);
	}
}

void UMyUserWidget::UpdateCoinsText()
{
	UMyGameInstanceCPP* gameInstance = Cast<UMyGameInstanceCPP>(GetGameInstance());
	
	if (IsValid(gameInstance))
	{
		coinsText->SetText(FText::AsNumber(gameInstance->coleccionable));
	}
}

void UMyUserWidget::UpdateDeathText()
{
	UMyGameInstanceCPP* gameInstance = Cast<UMyGameInstanceCPP>(GetGameInstance());
	
	if (IsValid(gameInstance))
	{
		coinsText->SetText(FText::AsNumber(gameInstance->coleccionable));
	}
}
