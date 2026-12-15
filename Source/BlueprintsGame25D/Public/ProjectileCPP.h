#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileCPP.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AProjectileCPP : public AActor
{
	GENERATED_BODY()

public:
	AProjectileCPP();

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnProjectileBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	void SetDamage(float NewDamage);
	void Launch(const FVector& Direction);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Damage")
	float Damage = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Knockback")
	float KnockbackStrength = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Knockback")
	float KnockbackUp = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Movement")
	float ProjectileSpeed = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Movement")
	float ProjectileGravity = 0.08f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	float ProjectileLifeSpan = 8.0f;

private:
	bool bHasHit = false;
};