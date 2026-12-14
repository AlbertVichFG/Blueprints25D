
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrapCPP.generated.h"

class UBoxComponent;

UCLASS()
class BLUEPRINTSGAME25D_API ATrapCPP : public AActor
{
	GENERATED_BODY()

public:
	ATrapCPP();

protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	UBoxComponent* damageZone;

	UPROPERTY(EditAnywhere, Category = "Trap Damage")
	float damage = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Trap Knockback")
	float knockbackForce = 1500.0f;

	UPROPERTY(EditAnywhere, Category = "Trap Knockback")
	float knockbackZ = 300.0f;

	UFUNCTION()
	void OnTrapOverlap(
		UPrimitiveComponent* overlappedComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherComponent,
		int32 otherBodyIndex,
		bool fromSweep,
		const FHitResult& sweepResult
	);
};
