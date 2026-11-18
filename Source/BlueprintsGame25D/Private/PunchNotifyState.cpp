// Fill out your copyright notice in the Description page of Project Settings.


#include "PunchNotifyState.h"

#include "MyCharacterCP.h"

void UPunchNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration,
                                    const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	//Executa quan comenca NotfyState
	AMyCharacterCP* myCharacter = Cast<AMyCharacterCP>(MeshComp->GetOwner());
	if (IsValid(myCharacter))
	{
		myCharacter->ActivateColliders();
	}
}

void UPunchNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	//Executa quan acaba el NotfyState
	AMyCharacterCP* myCharacter = Cast<AMyCharacterCP>(MeshComp->GetOwner());
	if (IsValid(myCharacter))
	{
		myCharacter->DeactivateColliders();
	}
}

void UPunchNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	//Executa cada frame NotfyState actiu
}
