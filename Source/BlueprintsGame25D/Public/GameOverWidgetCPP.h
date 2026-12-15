
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidgetCPP.generated.h"

class UButton;

UCLASS()
class BLUEPRINTSGAME25D_API UGameOverWidgetCPP : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta = (BindWidget))
	UButton* Btn_Continue;

	UFUNCTION()
	void ContinueToMainMenu();
};
