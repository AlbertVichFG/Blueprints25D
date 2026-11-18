// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacterCP.h"

#include <ThirdParty/ShaderConductor/ShaderConductor/External/DirectXShaderCompiler/include/dxc/DXIL/DxilConstants.h>

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AMyCharacterCP::AMyCharacterCP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Camera = CreateDefaultSubobject<UCameraComponent>("MyCamera");
	Camera->SetupAttachment(RootComponent);

	
	
	punchLeftCollider = CreateDefaultSubobject<USphereComponent>("Left punch");
	punchRightCollider = CreateDefaultSubobject<USphereComponent>("Right punch");
	
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules(
		EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,
		EAttachmentRule::KeepWorld, false );
	
	punchLeftCollider-> AttachToComponent(GetMesh(),attachmentRules, "LeftHand");
	punchRightCollider-> AttachToComponent(GetMesh(),attachmentRules, "RightHand");
	punchLeftCollider -> SetSphereRadius(18);
	punchRightCollider -> SetSphereRadius(18);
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
	
	
	if (IsValid(punchLeftCollider) && IsValid(punchRightCollider))
	{
		punchLeftCollider-> OnComponentBeginOverlap.AddDynamic(this, &AMyCharacterCP::OnPuchBeginOverlap);
		punchRightCollider-> OnComponentBeginOverlap.AddDynamic(this, &AMyCharacterCP::OnPuchBeginOverlap);
	}
}

// Called every frame
void AMyCharacterCP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (GetCharacterMovement()->IsFalling()==false)
	{
		jumping = false;
	}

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
	enhancedComponent->BindAction(moveAction,ETriggerEvent::Completed, this, &AMyCharacterCP::StopMove);
	enhancedComponent -> BindAction(jumpAction, ETriggerEvent::Started, this, &AMyCharacterCP::Jumping);
	enhancedComponent->BindAction(punchAction, ETriggerEvent::Started, this, &AMyCharacterCP::Punch);
	enhancedComponent->BindAction(pauseAction, ETriggerEvent::Started, this, &AMyCharacterCP::Pause);
	enhancedComponent->BindAction(heavyAction, ETriggerEvent::Started, this, &AMyCharacterCP::Heavy);
	enhancedComponent->BindAction(dashAction,ETriggerEvent::Started, this, &AMyCharacterCP::Dash);
}

void AMyCharacterCP::Move(const FInputActionValue& value)
{
	horizontal = value.Get<float>(); //metode
	AddMovementInput(FVector(0, horizontal,0));
	
	if (horizontal < 0)
	{
		GetMesh()->SetRelativeRotation(FRotator(0, -270, 0));
	}
	else if (horizontal > 0)
	{
		GetMesh()->SetRelativeRotation(FRotator(0, -90, 0));
	}
}

void AMyCharacterCP::StopMove()
{
	horizontal = 0;
}

void AMyCharacterCP::Jumping(const FInputActionValue& value)
{
	if (combo<1)
	{
		Jump();
		jumping = true;
	}
	
	
}



void AMyCharacterCP::Punch(const FInputActionValue& value)
{
	if (jumping == true)
	{
		return;
	}
	combo +=1;
	
	if (combo ==1)
	{
		PlayAnimMontage(punch1Montage);
		GetWorld()->GetTimerManager().SetTimer(timer, this,
			&AMyCharacterCP::ContinueCombo, punch1Montage->GetPlayLength());
	}
	
	
	
}

void AMyCharacterCP::ContinueCombo()
{
	switch (combo)
	{
	case 1:
		combo =0;
		break;
		
	case 2:
		PlayAnimMontage(punch2Montage);
		GetWorld()->GetTimerManager().SetTimer(timer, this,
			&AMyCharacterCP::ContinueCombo, punch2Montage->GetPlayLength());
		break;
		
	case 3:
		PlayAnimMontage(punch3Montage);
		GetWorld()->GetTimerManager().SetTimer(timer, this,
			&AMyCharacterCP::ContinueCombo, punch3Montage->GetPlayLength());
		break;
		
	default:
		combo =0;
		break;
	}
	
}

void AMyCharacterCP::Heavy(const FInputActionValue& value)
{
	
}

void AMyCharacterCP::Dash(const FInputActionValue& value)
{
	
}

void AMyCharacterCP::Pause(const FInputActionValue& value)
{
	
}

void AMyCharacterCP::OnPuchBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherOverlappedComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	/*EnemyController* enemyController = Cast<EnemyController>(otherActor);
	if (IsValid(enemyController))
	{
		enemyController.TakeDamage()
	}*/
}

void AMyCharacterCP::ActivateColliders()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMyCharacterCP::DeactivateColliders()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMyCharacterCP::TakeDamage(float damage)
{
	/*MyGameInstanceCPP* myGameInstance = Cast<MyGameInstanceCPP>(GetGameInstance());
	if (!IsValid(myGameInstance))
	{
		return;
	}
	myGameInstance.life -= damage;
	
	//Accedir UI Actualitzar bara Vida*/
}

