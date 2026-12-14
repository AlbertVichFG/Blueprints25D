#pragma once

#include "CoreMinimal.h"
#include "Engine/LevelScriptActor.h"
#include "MyLevel1CPP.generated.h"

class UBoxComponent;
class UWinWidgetCPP;

UCLASS()
class BLUEPRINTSGAME25D_API AMyLevel1CPP : public ALevelScriptActor
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UFUNCTION()
	void Win(
		UPrimitiveComponent* overlapComponent,
		AActor* otherActor,
		UPrimitiveComponent* otherComp,
		int32 bodyIndex,
		bool isSweep,
		const FHitResult& sweepResult
	);

private:
	UPROPERTY()
	UBoxComponent* winTrigger = nullptr;

	UPROPERTY()
	UWinWidgetCPP* winWidget = nullptr;

	bool bHasWon = false;

	FName nextLevelName = FName(TEXT("Lvl2"));
	FName mainMenuName = FName(TEXT("MainMenu"));
};
