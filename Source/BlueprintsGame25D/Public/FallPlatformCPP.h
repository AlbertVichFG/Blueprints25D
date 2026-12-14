
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FallPlatformCPP.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AFallPlatformCPP : public AActor
{
	GENERATED_BODY()

public:
	AFallPlatformCPP();

protected:
	virtual void BeginPlay() override;

	// Components existents del Blueprint
	UPROPERTY()
	UBoxComponent* fallTrigger;

	UPROPERTY()
	UStaticMeshComponent* fallMesh;

	// Temps configurables
	UPROPERTY(EditAnywhere, Category = "Fall Platform")
	float fallDelay = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Fall Platform")
	float respawnDelay = 3.0f;

	bool hasFallen = false;

	FTimerHandle fallTimer;
	FTimerHandle respawnTimer;

	UFUNCTION()
	void OnPlatformOverlap(
		UPrimitiveComponent* overlappedComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherComponent,
		int32 otherBodyIndex,
		bool fromSweep,
		const FHitResult& sweepResult
	);

	void Fall();
	void RespawnPlatform();
};
