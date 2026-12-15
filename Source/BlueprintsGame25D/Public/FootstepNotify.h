#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "FootstepNotify.generated.h"

class USoundBase;

UCLASS()
class BLUEPRINTSGAME25D_API UFootstepNotify : public UAnimNotify
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, Category = "Footstep")
	USoundBase* FootstepSound = nullptr;

	UPROPERTY(EditAnywhere, Category = "Footstep")
	float Volume = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Footstep")
	float Pitch = 1.0f;

	virtual void Notify(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference
	) override;
};