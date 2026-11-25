// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "MyUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class BLUEPRINTSGAME25D_API UMyUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BinWidget))
	UProgressBar* LifeBar;
	
	UPROPERTY(meta = (BinWidget))
	UTextBlock* coinsText;
	
	UPROPERTY(meta = (BinWidget))
	UTextBlock* deathText;
	
	void UpdateLifeBar();
	void UpdateCoinsText();
	void UpdateDeathText();
};
