
#include "MyGameInstanceCPP.h"

void UMyGameInstanceCPP::Init()
{
	Super::Init();

	life = maxLife;
}

void UMyGameInstanceCPP::SaveCheckpoint(FTransform newTransform)
{
	checkpointTransform = newTransform;
	hasCheckpoint = true;

	UE_LOG(LogTemp, Warning, TEXT("CHECKPOINT GUARDAT"));
}
