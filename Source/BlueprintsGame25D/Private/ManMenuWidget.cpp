// Fill out your copyright notice in the Description page of Project Settings.


#include "ManMenuWidget.h"

#include "Kismet/GameplayStatics.h"

void UManMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	
	play1Button->OnClicked.AddDynamic(this, &UManMenuWidget::Play1ButtonClicked);
	play2Button->OnClicked.AddDynamic(this, &UManMenuWidget::Play2ButtonClicked);
	exitButton->OnClicked.AddDynamic(this, &UManMenuWidget::ExitButtonClicked);
}

void UManMenuWidget::Play1ButtonClicked()
{
	UGameplayStatics::OpenLevel(this, "PlayGame");
}

void UManMenuWidget::Play2ButtonClicked()
{
	UGameplayStatics::OpenLevel(this, "Lvl2");
}

void UManMenuWidget::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
