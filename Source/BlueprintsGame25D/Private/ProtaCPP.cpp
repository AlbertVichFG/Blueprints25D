// Fill out your copyright notice in the Description page of Project Settings.


#include "ProtaCPP.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"

// Sets default values
AProtaCPP::AProtaCPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	camera = CreateDefaultSubobject<UCameraComponent>("MiCamera");
	camera->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AProtaCPP::BeginPlay()
{
	Super::BeginPlay();
	//base.Start(); Per heredar
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (IsValid(playerController))
	{
		/*UEnhancedInputLocalPlayerSubsystem* subsystem = ULocalPlayer <UEnhancedInputLocalPlayerSubsystem>(playerController -> GetLocalPlayer());
		if (IsValid(subsystem))
		{
			subsystem -> AddMappingContext(miInputMapping, 1);
		}*/
	}
}

// Called every frame
void AProtaCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AProtaCPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* enhancedComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!IsValid(enhancedComponent))
	{
		return;
	}
	
	//enhancedComponent -> BindAction(moveAction, ETriggerEvent::Triggered, this, &AProtaCPP::Move);
}

/*void AProtaCPP::Move(const FInputActionValue* & value)
{
	float inputValue = value->Get<float>(); 
	AddMovementInput(FVector(0, inputValue, 0));
}*/

