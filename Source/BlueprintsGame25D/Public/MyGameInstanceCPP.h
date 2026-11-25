// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstanceCPP.generated.h"

/**
 * 
 */
UCLASS()
class BLUEPRINTSGAME25D_API UMyGameInstanceCPP : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	float life;
	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	float maxLife=10;
	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	int coleccionable=0;
	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	int deathCounter=0;
	
	int comboStage = 0;
//	UFUNCTION(BlueprintCallable)
//	virtual void Init() override; //S'executa al iniciar el game instance
};
