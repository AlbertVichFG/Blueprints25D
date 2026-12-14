
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "EnemyAnimInstance.generated.h"

UCLASS()
class BLUEPRINTSGAME25D_API UEnemyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:

	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float Horizontal = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float Vertical = 0.0f;
};
