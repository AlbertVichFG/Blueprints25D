// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyUserWidget.h"
#include "GameFramework/Character.h"
#include "MyCharacterCP.generated.h"

class UCameraComponent; //Ref "blanda" No inclou tot només sap que existeix
class UInputMappingContext;
class UInputAction;
class UAnimMontage;
class USphereComponent;


struct FInputActionValue;

UCLASS()
class BLUEPRINTSGAME25D_API AMyCharacterCP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyCharacterCP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	int combo;
	int comboStage = 0;
	bool jumping;
	float horizontal;
	FTimerHandle timer;
	FTimerHandle timer2;
	bool death;
	
	UPROPERTY(EditAnywhere, Category = Components) //MACRO
	UCameraComponent* Camera;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchLeftCollider;
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchRightCollider;
	
	
	UPROPERTY(EditAnywhere, Category=Input) //Això permet editar des del bluePrint SerializeFild
	UInputMappingContext* mappingContext;
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* moveAction;
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* jumpAction;
	
	
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* punchAction;
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* heavyAction;
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* dashAction;
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* pauseAction;
	
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* punch1Montage;
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* punch2Montage;
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* punch3Montage;
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* heavyMontage;
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* hitMontage;
	
	UPROPERTY(EditAnywhere, Category=Animations)
	UAnimMontage* dashMontage;
	
	UPROPERTY(EditAnywhere, Category=UI)
	TSubclassOf<UMyUserWidget> myUserWidgetClass; //Aixo agafa un classe
	UPROPERTY(EditAnywhere, Category=UI)
	UMyUserWidget* gameplayWidget;//Aixo agafa un obj
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& value); //
	
	void StopMove();
	
	void Jumping(const FInputActionValue& value);
	
	void Punch(const FInputActionValue& value);
	
	void ContinueCombo();
	
	void Heavy(const FInputActionValue& value);
	
	void Dash(const FInputActionValue& value);
	
	void Pause(const FInputActionValue& value);
	
	UFUNCTION()
	void OnPuchBeginOverlap(
		UPrimitiveComponent* overlappedComponent, 
		AActor* otherActor, UPrimitiveComponent* otherOverlappedComponent,
		int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	void ActivateColliders();
	
	void DeactivateColliders();
	
	void TakeDamage(float damage);
	
	void RecuperarInputs();
};
