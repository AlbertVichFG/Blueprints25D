// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacterCP.h"

#include <ThirdParty/ShaderConductor/ShaderConductor/External/DirectXShaderCompiler/include/dxc/DXIL/DxilConstants.h>

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AMyCharacterCP::AMyCharacterCP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Camera = CreateDefaultSubobject<UCameraComponent>("MyCamera");
	Camera->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AMyCharacterCP::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	UEnhancedInputLocalPlayerSubsystem* subsystem = 
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer());
	
	if (!IsValid(subsystem))
	{
		return;
	}
	
	subsystem -> AddMappingContext(mappingContext, 0);
	
	//UE_Log(LogTemp, Log, TEXT("Alvartio Debug Test"));  DEBUG CONSOLA
	//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Purple, TEXT("Alvarito debug Test Player"));
}

// Called every frame
void AMyCharacterCP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyCharacterCP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* enhancedComponent =
		Cast<UEnhancedInputComponent>(PlayerInputComponent); 
	if (!IsValid(enhancedComponent))
	{
		return;
	}
	
	enhancedComponent -> BindAction(moveAction, ETriggerEvent::Triggered, this, &AMyCharacterCP::Move); //Ultim ref punter
	
}

void AMyCharacterCP::Move(const FInputActionValue& value)
{
	float inputValue = value.Get<float>(); //metode
	AddMovementInput(FVector(0, inputValue,0));
}

