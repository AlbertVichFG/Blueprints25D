
#include "DeathZoneCPP.h"
#include "MyCharacterCP.h"
#include "Components/BoxComponent.h"

ADeathZoneCPP::ADeathZoneCPP()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADeathZoneCPP::BeginPlay()
{
	Super::BeginPlay();

	deathZoneBox = FindComponentByClass<UBoxComponent>();

	if (IsValid(deathZoneBox))
	{
		deathZoneBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		deathZoneBox->SetCollisionResponseToAllChannels(ECR_Ignore);
		deathZoneBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
		deathZoneBox->SetGenerateOverlapEvents(true);

		deathZoneBox->OnComponentBeginOverlap.AddDynamic(
			this,
			&ADeathZoneCPP::OnDeathZoneOverlap
		);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("DEATH ZONE: No s'ha trobat el Trigger"));
	}
}

void ADeathZoneCPP::OnDeathZoneOverlap(
	UPrimitiveComponent* overlappedComponent,
	AActor* otherActor,
	UPrimitiveComponent* otherComponent,
	int32 otherBodyIndex,
	bool fromSweep,
	const FHitResult& sweepResult)
{
	AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);

	if (!IsValid(player) || player->death)
		return;

	player->Die();
}
