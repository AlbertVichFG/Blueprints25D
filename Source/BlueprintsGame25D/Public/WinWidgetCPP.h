
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinWidgetCPP.generated.h"

class UButton;

UCLASS()
class BLUEPRINTSGAME25D_API UWinWidgetCPP : public UUserWidget
{
	GENERATED_BODY()

public:
	void ConfigureWinWidget(bool hasNextLevel, FName nextLevel, FName mainMenu);

protected:
	virtual void NativeOnInitialized() override;

private:
	UPROPERTY(meta = (BindWidget))
	UButton* nextLevelButon;

	UPROPERTY(meta = (BindWidget))
	UButton* mainMenuButon;

	bool bHasNextLevel = false;

	FName nextLevelName = NAME_None;
	FName mainMenuName = NAME_None;

	UFUNCTION()
	void OnNextLevelClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	void ReturnToGameInput();
};
