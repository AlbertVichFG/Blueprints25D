// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyPunchControllerCPP.h"

#include "MyCharacterCP.h"
#include "Perception/PawnSensingComponent.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "Components/SphereComponent.h"
#include "Components/CapsuleComponent.h"
#include "Animation/AnimMontage.h"
#include "Runtime/AIModule/Classes/Perception/PawnSensingComponent.h"


// Sets default values
AEnemyPunchControllerCPP::AEnemyPunchControllerCPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>("PawnSensing");
	
	punchLeftCollider = CreateDefaultSubobject<USphereComponent>("Left punch");

	
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules(
	EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,
	EAttachmentRule::KeepWorld, false );
	
	punchLeftCollider->SetupAttachment(GetMesh(), TEXT("LeftHand"));
	
	punchLeftCollider -> SetSphereRadius(30);
	
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	punchLeftCollider->SetCollisionResponseToAllChannels(ECR_Ignore);
	punchLeftCollider->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

// Called when the game starts or when spawned
void AEnemyPunchControllerCPP::BeginPlay()
{
	Super::BeginPlay();
	pawnSensing->OnSeePawn.AddDynamic(this, &AEnemyPunchControllerCPP::OnVerPawn);
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		aiController->ReceiveMoveCompleted.AddDynamic(this, &AEnemyPunchControllerCPP::OnMoveCompleted);
	}
	
	
	if (IsValid(punchLeftCollider))
	{
		punchLeftCollider->OnComponentBeginOverlap.AddDynamic(
	this, &AEnemyPunchControllerCPP::OnPuchBeginOverlap);
	}
}

// Called every frame
void AEnemyPunchControllerCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemyPunchControllerCPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyPunchControllerCPP::OnVerPawn(APawn* pawn)
{
	AMyCharacterCP* player = Cast<AMyCharacterCP>(pawn);
	
	if (IsValid(player))
	{
		AAIController* aiController = Cast<AAIController>(GetController());
		if (IsValid(aiController))
		{
			aiController->MoveToActor(pawn,100);
			aiController->ReceiveMoveCompleted;
		}
	}
}

void AEnemyPunchControllerCPP::OnMoveCompleted(FAIRequestID aiID,EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "Succes");
	}else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "No Arribo");
	}
}

void AEnemyPunchControllerCPP::OnPuchBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherOverlappedComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
}

void AEnemyPunchControllerCPP::ActivateColliders()
{
	
}

void AEnemyPunchControllerCPP::DeactivateColliders()
{
	
}

void AEnemyPunchControllerCPP::TakeDamage(float damage)
{
	
}

