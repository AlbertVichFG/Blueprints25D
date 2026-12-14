
#include "CheckpointCPP.h"

#include "MyCharacterCP.h"
#include "MyGameInstanceCPP.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

ACheckpointCPP::ACheckpointCPP()
{
	PrimaryActorTick.bCanEverTick = false;

	checkpointBox = CreateDefaultSubobject<UBoxComponent>(
		TEXT("CheckpointBox")
	);

	RootComponent = checkpointBox;

	checkpointBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	checkpointBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	checkpointBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	checkpointBox->SetGenerateOverlapEvents(true);
}

void ACheckpointCPP::BeginPlay()
{
	Super::BeginPlay();

	checkpointBox->OnComponentBeginOverlap.AddDynamic(
		this,
		&ACheckpointCPP::OnCheckpointOverlap
	);
}

void ACheckpointCPP::OnCheckpointOverlap(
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

	UMyGameInstanceCPP* gameInstance =
		Cast<UMyGameInstanceCPP>(GetGameInstance());

	if (!IsValid(gameInstance))
		return;

	FTransform spawnTransform = player->GetActorTransform();

	// Guardem la posició del checkpoint, no la del jugador.
	spawnTransform.SetLocation(GetActorLocation());

	gameInstance->SaveCheckpoint(spawnTransform);
}
