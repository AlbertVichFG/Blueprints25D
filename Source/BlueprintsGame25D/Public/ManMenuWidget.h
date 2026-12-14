#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ManMenuWidget.generated.h"

class UButton;

UCLASS()
class BLUEPRINTSGAME25D_API UManMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta = (BindWidget))
	UButton* play1Button;

	UPROPERTY(meta = (BindWidget))
	UButton* play2Button;

	UPROPERTY(meta = (BindWidget))
	UButton* exitButton;

	UFUNCTION()
	void Play1ButtonClicked();

	UFUNCTION()
	void Play2ButtonClicked();

	UFUNCTION()
	void ExitButtonClicked();
};
