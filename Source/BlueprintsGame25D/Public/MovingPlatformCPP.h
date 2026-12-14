
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatformCPP.generated.h"

class UStaticMeshComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AMovingPlatformCPP : public AActor
{
	GENERATED_BODY()

public:
	AMovingPlatformCPP();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* platformMesh;

	UPROPERTY(EditAnywhere, Category = "Movement")
	FVector moveOffset = FVector(0.0f, 0.0f, 500.0f);

	UPROPERTY(EditAnywhere, Category = "Movement")
	float moveSpeed = 200.0f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float waitTime = 2.0f;

	FVector pointA;
	FVector pointB;
	FVector targetLocation;

	FTimerHandle waitTimer;

	bool movingToB = true;
	bool waiting = false;

	void MovePlatform(float DeltaTime);
	void StartMoving();
	void WaitAtPoint();
	void ChangeDirection();

public:
	virtual void Tick(float DeltaTime) override;
};
