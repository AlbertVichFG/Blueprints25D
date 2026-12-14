#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinWidgetCPP.generated.h"

class UButton;
class UTextBlock;

UCLASS()
class BLUEPRINTSGAME25D_API UWinWidgetCPP : public UUserWidget
{
	GENERATED_BODY()

public:
	// Configura quins mapes carregarà cada botó.
	void ConfigureWinWidget(bool hasNextLevel, FName nextLevel, FName mainMenu);

protected:
	virtual void NativeOnInitialized() override;

private:
	UPROPERTY()
	UButton* nextLevelButton;

	UPROPERTY()
	UButton* mainMenuButton;

	UPROPERTY()
	UTextBlock* titleText;

	bool bHasNextLevel = false;
	FName nextLevelName = NAME_None;
	FName mainMenuName = NAME_None;

	void BuildInterface();

	UFUNCTION()
	void OnNextLevelClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	void ReturnToGameInput();
};
