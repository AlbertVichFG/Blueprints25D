
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HealPickupCPP.generated.h"

class UCapsuleComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AHealPickupCPP : public AActor
{
	GENERATED_BODY()

public:
	AHealPickupCPP();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, Category = "Healing")
	float healAmount = 10.0f;

	UPROPERTY()
	UCapsuleComponent* pickupCollider;

	bool hasBeenCollected = false;

	UFUNCTION()
	void OnPickupOverlap(
		UPrimitiveComponent* overlappedComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherComponent,
		int32 otherBodyIndex,
		bool fromSweep,
		const FHitResult& sweepResult
	);
};
