#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MainMenuGameModeCPP.generated.h"

class UManMenuWidget;

UCLASS()
class BLUEPRINTSGAME25D_API AMainMenuGameModeCPP : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMainMenuGameModeCPP();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	UManMenuWidget* mainMenuWidget;
};