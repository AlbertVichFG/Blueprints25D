// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyCharacterCP.h"
#include "Animation/AnimInstance.h"
#include "MyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class BLUEPRINTSGAME25D_API UMyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	
	AMyCharacterCP* prota;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float horizontal;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool jumping;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool death;
	
	
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; //com update Blueprint anim
	
	virtual void NativeInitializeAnimation() override; //Com start del blueprint anim
	
};
