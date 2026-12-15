#include "CoinCPP.h"

#include "MyCharacterCP.h"
#include "MyGameInstanceCPP.h"
#include "Components/SphereComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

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

	if (!IsValid(player))
		return;

	UMyGameInstanceCPP* gameInstance =
		Cast<UMyGameInstanceCPP>(GetGameInstance());

	if (!IsValid(gameInstance))
		return;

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

	// Reproduir el so una sola vegada abans de destruir la moneda.
	if (IsValid(coinSound))
	{
		UGameplayStatics::PlaySound2D(this, coinSound);
	}

	Destroy();
}
