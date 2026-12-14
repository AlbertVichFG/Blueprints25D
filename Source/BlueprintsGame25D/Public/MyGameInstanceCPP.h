
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstanceCPP.generated.h"

UCLASS()
class BLUEPRINTSGAME25D_API UMyGameInstanceCPP : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	float life = 10.0f;

	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	float maxLife = 10.0f;

	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	int coleccionable = 0;

	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	int deathCounter = 0;

	int comboStage = 0;

	// Checkpoint
	UPROPERTY()
	FTransform checkpointTransform;

	UPROPERTY()
	bool hasCheckpoint = false;

	virtual void Init() override;

	void SaveCheckpoint(FTransform newTransform);
};
