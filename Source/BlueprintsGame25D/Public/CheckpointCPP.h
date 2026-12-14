
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckpointCPP.generated.h"

class UBoxComponent;

UCLASS()
class BLUEPRINTSGAME25D_API ACheckpointCPP : public AActor
{
	GENERATED_BODY()

public:
	ACheckpointCPP();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* checkpointBox;

	UFUNCTION()
	void OnCheckpointOverlap(
		UPrimitiveComponent* overlappedComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherComponent,
		int32 otherBodyIndex,
		bool fromSweep,
		const FHitResult& sweepResult
	);
};
