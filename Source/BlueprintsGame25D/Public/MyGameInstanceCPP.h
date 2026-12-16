
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MyGameInstanceCPP.generated.h"

class USoundBase;
class UAudioComponent;
class UWorld;

UCLASS()
class BLUEPRINTSGAME25D_API UMyGameInstanceCPP : public UGameInstance
{
	GENERATED_BODY()

public:

	// PLAYER PARAMETERS
	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	float life = 10.0f;

	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	float maxLife = 10.0f;

	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	int coleccionable = 0;

	UPROPERTY(EditAnywhere, Category = "PlayerParameters")
	int deathCounter = 0;

	int comboStage = 0;

	UMyGameInstanceCPP();

	// CHECKPOINT
	UPROPERTY()
	FTransform checkpointTransform;

	UPROPERTY()
	bool hasCheckpoint = false;

	// AUDIO MANAGER
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* backgroundMusic = nullptr;

	UPROPERTY(EditAnywhere, Category = "Audio")
	float musicVolume = 0.35f;

	UPROPERTY()
	UAudioComponent* backgroundMusicComponent = nullptr;

	// LEVEL TRANSITION
	UPROPERTY()
	bool bPreserveStatsOnNextLevel = false;

	// FUNCTIONS
	virtual void Init() override;
	virtual void OnStart() override;

	void SaveCheckpoint(FTransform newTransform);

	void StartBackgroundMusic();
	void RestartBackgroundMusic();
	void PauseBackgroundMusic();
	void ResumeBackgroundMusic();

	void PrepareNewGame();
	void PrepareNextLevel(bool preserveStats);

	void HandlePostLoadMap(UWorld* LoadedWorld);
};
