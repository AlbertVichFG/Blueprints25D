
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseWidgetCPP.generated.h"

class UButton;
class UGameOverWidgetCPP;

UCLASS()
class BLUEPRINTSGAME25D_API UPauseWidgetCPP : public UUserWidget
{
	GENERATED_BODY()

public:
	UPauseWidgetCPP(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Resume;

	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Restart;

	UPROPERTY(meta = (BindWidget))
	UButton* Btn_MainMenu;

	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Exit;

	UPROPERTY()
	TSubclassOf<UGameOverWidgetCPP> gameOverWidgetClass;

	UFUNCTION()
	void ResumeGame();

	UFUNCTION()
	void RestartLevel();

	UFUNCTION()
	void ReturnToMainMenu();

	UFUNCTION()
	void ExitGame();
};
