// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBaseCPP.h"

AMyGameModeBaseCPP::AMyGameModeBaseCPP()
{
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawn 
	(TEXT("/Game/BluePrintsCPP/MyCharacterCP_BP"));
	if (PlayerPawn.Class != NULL)
	{
		DefaultPawnClass = PlayerPawn.Class;
	}
}
