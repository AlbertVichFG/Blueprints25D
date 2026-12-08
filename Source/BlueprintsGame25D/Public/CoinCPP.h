
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CoinCPP.generated.h"

class USphereComponent;

UCLASS()
class BLUEPRINTSGAME25D_API ACoinCPP : public AActor
{
	GENERATED_BODY()

public:
	ACoinCPP();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnCoinOverlap(
		UPrimitiveComponent* overlappedComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherOverlappedComponent,
		int32 otherBodyIndex,
		bool fromSweep,
		const FHitResult& sweepResult
	);
};
