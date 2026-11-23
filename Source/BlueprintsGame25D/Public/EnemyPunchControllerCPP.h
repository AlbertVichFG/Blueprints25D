// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include  "AITypes.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "EnemyPunchControllerCPP.generated.h"

class UAnimMontage;
class USphereComponent;

class UPawnSensingComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AEnemyPunchControllerCPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyPunchControllerCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* punchMontage;
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* hitMontage;
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchLeftCollider;
	
	
	UPROPERTY(EditAnywhere)
	UPawnSensingComponent* pawnSensing;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UFUNCTION()
	void OnVerPawn (APawn* pawn);
	
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID aiID,EPathFollowingResult::Type result);
	
	UFUNCTION()
	void OnPuchBeginOverlap(
		UPrimitiveComponent* overlappedComponent, 
		AActor* otherActor, UPrimitiveComponent* otherOverlappedComponent,
		int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	
	void ActivateColliders();
	
	void DeactivateColliders();
	
	void TakeDamage(float damage);
	

};
