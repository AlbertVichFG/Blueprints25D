
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "MyUserWidget.generated.h"

UCLASS()
class BLUEPRINTSGAME25D_API UMyUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(meta = (BindWidget))
	UProgressBar* LifeBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* coinsTexta;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* deathTexta;

	void UpdateLifeBar();
	void UpdateCoinsText();
	void UpdateDeathText();
};
