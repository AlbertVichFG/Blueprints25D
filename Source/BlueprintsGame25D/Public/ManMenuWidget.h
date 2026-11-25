// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "ManMenuWidget.generated.h"

/**
 * 
 */
UCLASS()
class BLUEPRINTSGAME25D_API UManMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected: //
	
	virtual void NativeConstruct() override;

public:
	
	
	UPROPERTY(meta=(BindWidget))
	UButton* play1Button;
	UPROPERTY(meta=(BindWidget))
	UButton* play2Button;
	UPROPERTY(meta=(BindWidget))
	UButton* exitButton;
	
	UFUNCTION()
	void Play1ButtonClicked();
	UFUNCTION()
	void Play2ButtonClicked();
	
	UFUNCTION()
	void ExitButtonClicked();
	
};
