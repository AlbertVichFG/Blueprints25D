// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
//#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "ProtaCPP.generated.h"

class UCameraComponent;

class UInputMappingContext;

class UInputAction;

class UInputComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AProtaCPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AProtaCPP(); //constructor

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override; //start de Unity

public:	
	UPROPERTY(EditAnywhere, Category = Components)
	UCameraComponent* camera;
	
	UPROPERTY(EditAnywhere, Category=Input) //Això permet editar des del bluePrint SerializeFild
	UInputMappingContext* miInputMapping;
	
	UPROPERTY(EditAnywhere, Category=Input)
	UInputAction* moveAction;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override; //update Unity

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	//void Move(const FInputActionValue* & value);
	
		
	

};
