
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyRangeCPP.generated.h"

class USphereComponent;
class UAnimMontage;
class AProjectileCPP;
class USceneComponent;

UCLASS()
class BLUEPRINTSGAME25D_API AEnemyRangeCPP : public ACharacter
{
    GENERATED_BODY()

public:
    AEnemyRangeCPP();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION()
    void OnDetectionBeginOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );

    UFUNCTION()
    void OnDetectionEndOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex
    );

    UFUNCTION()
    void TakeDamage(float DamageAmount);

protected:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
    USphereComponent* DetectionZone;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Detection")
    float DetectionRadius = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
    float AttackRange = 750.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
    float AttackCooldown = 3.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
    float ThrowDelay = 0.4f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
    float EnemyHealth = 3.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
    TSubclassOf<AProjectileCPP> ProjectileClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
    float ProjectileDamage = 4.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Animation")
    UAnimMontage* ThrowMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Animation")
    UAnimMontage* HitMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Animation")
    UAnimMontage* DeathMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Rotation")
    float FacePositiveYaw = 90.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Rotation")
    float FaceNegativeYaw = -90.0f;

private:

    UPROPERTY()
    AActor* TargetPlayer = nullptr;

    UPROPERTY()
    USceneComponent* ProjectileSpawnPoint = nullptr;

    FTimerHandle AttackTimer;
    FTimerHandle ThrowTimer;
    FTimerHandle HitTimer;

    bool bIsAttacking = false;
    bool bIsReceivingHit = false;
    bool bIsDead = false;

    void FindProjectileSpawnPoint();

    void TryAttack();
    void StartAttack();
    void FireProjectile();
    void FinishAttack();
    void FinishHit();
    void FacePlayer();
    void Die();
};
