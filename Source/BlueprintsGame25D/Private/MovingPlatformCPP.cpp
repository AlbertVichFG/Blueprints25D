
#include "MovingPlatformCPP.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"

AMovingPlatformCPP::AMovingPlatformCPP()
{
	PrimaryActorTick.bCanEverTick = true;

	platformMesh = CreateDefaultSubobject<UStaticMeshComponent>(
		TEXT("PlatformMesh")
	);

	RootComponent = platformMesh;

	platformMesh->SetMobility(EComponentMobility::Movable);
}

void AMovingPlatformCPP::BeginPlay()
{
	Super::BeginPlay();

	pointA = GetActorLocation();
	pointB = pointA + moveOffset;

	targetLocation = pointB;

	if (moveSpeed <= 0.0f)
		moveSpeed = 200.0f;

	StartMoving();
}

void AMovingPlatformCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MovePlatform(DeltaTime);
}

void AMovingPlatformCPP::MovePlatform(float DeltaTime)
{
	if (waiting)
		return;

	FVector currentLocation = GetActorLocation();

	FVector newLocation = FMath::VInterpConstantTo(
		currentLocation,
		targetLocation,
		DeltaTime,
		moveSpeed
	);

	SetActorLocation(newLocation);

	if (FVector::DistSquared(newLocation, targetLocation) < 1.0f)
	{
		SetActorLocation(targetLocation);
		WaitAtPoint();
	}
}

void AMovingPlatformCPP::StartMoving()
{
	waiting = false;

	targetLocation = movingToB ? pointB : pointA;
}

void AMovingPlatformCPP::WaitAtPoint()
{
	if (waiting)
		return;

	waiting = true;

	GetWorld()->GetTimerManager().SetTimer(
		waitTimer,
		this,
		&AMovingPlatformCPP::ChangeDirection,
		FMath::Max(0.0f, waitTime),
		false
	);
}

void AMovingPlatformCPP::ChangeDirection()
{
	movingToB = !movingToB;

	StartMoving();
}
