#include "FootstepNotify.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SkeletalMeshComponent.h"
#include "Sound/SoundBase.h"

void UFootstepNotify::Notify(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference
)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp) || !IsValid(FootstepSound))
	{
		return;
	}

	UGameplayStatics::PlaySoundAtLocation(
		MeshComp,
		FootstepSound,
		MeshComp->GetComponentLocation(),
		Volume,
		Pitch
	);
}