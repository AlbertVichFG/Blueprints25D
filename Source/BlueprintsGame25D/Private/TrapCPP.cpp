
#include "TrapCPP.h"

#include "MyCharacterCP.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"

ATrapCPP::ATrapCPP()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATrapCPP::BeginPlay()
{
	Super::BeginPlay();

	// Recuperar el component DMGZONE del Blueprint
	damageZone = FindComponentByClass<UBoxComponent>();

	if (IsValid(damageZone))
	{
		damageZone->SetCollisionEnabled(
			ECollisionEnabled::QueryOnly
		);

		damageZone->SetCollisionObjectType(ECC_WorldDynamic);

		damageZone->SetCollisionResponseToAllChannels(ECR_Ignore);

		damageZone->SetCollisionResponseToChannel(
			ECC_Pawn,
			ECR_Overlap
		);

		damageZone->SetGenerateOverlapEvents(true);

		damageZone->OnComponentBeginOverlap.AddDynamic(
			this,
			&ATrapCPP::OnTrapOverlap
		);

		UE_LOG(LogTemp, Warning, TEXT("TRAP: DMGZONE configurat correctament"));
	}
}

void ATrapCPP::OnTrapOverlap(
	UPrimitiveComponent* overlappedComponent,
	AActor* otherActor,
	UPrimitiveComponent* otherComponent,
	int32 otherBodyIndex,
	bool fromSweep,
	const FHitResult& sweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("TRAP: OVERLAP DETECTAT"));
	
	AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);

	if (!IsValid(player) || player->death)
		return;

	// Aplicar dany
	player->TakeDamage(damage);

	// Direcció de l'empenta: allunyar el jugador de la trampa
	float directionY = player->GetActorLocation().Y -
					   GetActorLocation().Y;

	directionY = directionY >= 0.0f ? 1.0f : -1.0f;

	// Knockback en el pla Y/Z, sense moviment en X
	FVector launchVelocity(
		0.0f,
		directionY * knockbackForce,
		knockbackZ
	);

	player->LaunchCharacter(
		launchVelocity,
		true,
		true
	);

	UE_LOG(LogTemp, Warning, TEXT("TRAP: Player hit"));
}
