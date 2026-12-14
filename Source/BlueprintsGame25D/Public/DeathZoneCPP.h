
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DeathZoneCPP.generated.h"

class UBoxComponent;

UCLASS()
class BLUEPRINTSGAME25D_API ADeathZoneCPP : public AActor
{
	GENERATED_BODY()

public:
	ADeathZoneCPP();

protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	UBoxComponent* deathZoneBox;

	UFUNCTION()
	void OnDeathZoneOverlap(
		UPrimitiveComponent* overlappedComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherComponent,
		int32 otherBodyIndex,
		bool fromSweep,
		const FHitResult& sweepResult
	);
};
