
#include "HealPickupCPP.h"

#include "MyCharacterCP.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"

AHealPickupCPP::AHealPickupCPP()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AHealPickupCPP::BeginPlay()
{
	Super::BeginPlay();

	// Recuperar el Capsule que ja existeix al Blueprint.
	pickupCollider = FindComponentByClass<UCapsuleComponent>();

	if (IsValid(pickupCollider))
	{
		pickupCollider->SetGenerateOverlapEvents(true);

		pickupCollider->OnComponentBeginOverlap.AddDynamic(
			this,
			&AHealPickupCPP::OnPickupOverlap
		);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("HEAL PICKUP: No s'ha trobat Capsule"));
	}
}

void AHealPickupCPP::OnPickupOverlap(
	UPrimitiveComponent* overlappedComponent,
	AActor* otherActor,
	UPrimitiveComponent* otherComponent,
	int32 otherBodyIndex,
	bool fromSweep,
	const FHitResult& sweepResult)
{
	if (hasBeenCollected || !IsValid(otherActor))
		return;

	AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);

	if (!IsValid(player))
		return;

	// Només recollir si realment recupera vida.
	if (!player->Heal(healAmount))
		return;

	hasBeenCollected = true;

	if (IsValid(pickupCollider))
		pickupCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Destroy();
}

