// Fill out your copyright notice in the Description page of Project Settings.


#include "MyLevel1CPP.h"

#include "EngineUtils.h"
#include "Components/BoxComponent.h"

void AMyLevel1CPP::BeginPlay()
{
	Super::BeginPlay();
	
	for (TActorIterator<AActor> actores(GetWorld()); actores; ++actores)
	{
		if (actores->ActorHasTag("Meta"))
		{
			winTrigger = actores->FindComponentByClass<UBoxComponent>();
		}
	}
	
	if (IsValid(winTrigger))
	{
		winTrigger->OnComponentBeginOverlap.AddDynamic(this, &AMyLevel1CPP::Win);

	}
	
}

void AMyLevel1CPP::Win(UPrimitiveComponent* overlapComponent, AActor* otherActor,
		UPrimitiveComponent* otherComp, int bodyIndex, bool isSweep, const FHitResult& sweepResult)
{
	//player arriba meta
}
