// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/LevelScriptActor.h"
#include "MyLevel1CPP.generated.h"
class UBoxComponent;


/**
 * 
 */
UCLASS()
class BLUEPRINTSGAME25D_API AMyLevel1CPP : public ALevelScriptActor
{
	GENERATED_BODY()

public:
	UBoxComponent* winTrigger;
	
	virtual void BeginPlay() override;
//	virutal void Tick(float DeltaTime) override;
	
	void Win(UPrimitiveComponent* overlapComponent, AActor* otherActor,
		UPrimitiveComponent* otherComp, int bodyIndex, bool isSweep, const FHitResult& sweepResult);
	
};
