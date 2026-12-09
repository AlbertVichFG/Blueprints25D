#include "CoinCPP.h"

#include "MyCharacterCP.h"
#include "MyGameInstanceCPP.h"
#include "Components/SphereComponent.h"
#include "Engine/Engine.h"

ACoinCPP::ACoinCPP()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ACoinCPP::BeginPlay()
{
	Super::BeginPlay();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1, 5.0f, FColor::Green, TEXT("COIN BEGIN PLAY")
		);
	}

	USphereComponent* sphere =
		FindComponentByClass<USphereComponent>();

	if (IsValid(sphere))
	{
		sphere->OnComponentBeginOverlap.AddDynamic(
			this, &ACoinCPP::OnCoinOverlap
		);
	}
	else if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1, 5.0f, FColor::Red, TEXT("NO TROBO LA SPHERE")
		);
	}
}


void ACoinCPP::OnCoinOverlap(
	UPrimitiveComponent* overlappedComponent,
	AActor* otherActor,
	UPrimitiveComponent* otherOverlappedComponent,
	int32 otherBodyIndex,
	bool fromSweep,
	const FHitResult& sweepResult
)
{
	AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);

	if (IsValid(player))
	{
		UMyGameInstanceCPP* gameInstance =
			Cast<UMyGameInstanceCPP>(GetGameInstance());

		if (IsValid(gameInstance))
		{
			gameInstance->coleccionable++;

			if (IsValid(player->gameplayWidget))
			{
				player->gameplayWidget->UpdateCoinsText();
			}

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(
					-1,
					3.0f,
					FColor::Yellow,
					FString::Printf(
						TEXT("Monedes: %d"),
						gameInstance->coleccionable
					)
				);
			}

			Destroy();
		}
	}
}

