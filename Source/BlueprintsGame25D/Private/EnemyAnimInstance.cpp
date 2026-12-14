
#include "EnemyAnimInstance.h"
#include "GameFramework/Actor.h"

void UEnemyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	AActor* owner = GetOwningActor();

	if (!IsValid(owner))
	{
		Horizontal = 0.0f;
		Vertical = 0.0f;
		return;
	}

	FVector velocity = owner->GetVelocity();

	// El joc es mou horitzontalment per l'eix Y.
	Horizontal = FMath::Clamp(
		FMath::Abs(velocity.Y),
		0.0f,
		600.0f
	);

	// No utilitzem moviment vertical al BlendSpace.
	Vertical = 0.0f;
}
