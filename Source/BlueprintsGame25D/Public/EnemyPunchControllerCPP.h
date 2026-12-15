#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "EnemyPunchControllerCPP.generated.h"

class UAnimMontage;
class USphereComponent;
class UPawnSensingComponent;
class APawn;

UCLASS()
class BLUEPRINTSGAME25D_API AEnemyPunchControllerCPP : public ACharacter
{
    GENERATED_BODY()

public:
    AEnemyPunchControllerCPP();

protected:
    virtual void BeginPlay() override;

public:
    // VIDA
    UPROPERTY(EditAnywhere, Category = Health)
    float maxHealth = 30.0f;

    UPROPERTY(VisibleAnywhere, Category = Health)
    float health = 30.0f;

    bool isDead = false;

    // ANIMACIONS
    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* punchMontage = nullptr;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* hitMontage = nullptr;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* deathMontage = nullptr;

    // COMPONENTS
    UPROPERTY(EditAnywhere, Category = Components)
    USphereComponent* punchLeftCollider;

    UPROPERTY(EditAnywhere, Category = Components)
    UPawnSensingComponent* pawnSensing;

    // COMBAT
    UPROPERTY(EditAnywhere, Category = Combat)
    float attackRange = 140.0f;

    UPROPERTY(EditAnywhere, Category = Combat)
    float damage = 10.0f;

    UPROPERTY(EditAnywhere, Category = Combat)
    float punchHitDelay = 0.25f;

    UPROPERTY(EditAnywhere, Category = Combat)
    float punchHitDuration = 0.20f;

    UPROPERTY(EditAnywhere, Category = Combat)
    float attackCooldown = 0.50f;

    // PLAYER
    UPROPERTY()
    APawn* targetPlayer;

    // ESTATS
    bool isAttacking = false;
    bool canAttack = true;
    bool hasHitPlayer = false;
    bool isMovingToTarget = false;
    bool isReceivingHit = false;

    FRotator attackRotation;

    // TIMERS
    FTimerHandle attackTimer;
    FTimerHandle punchActivateTimer;
    FTimerHandle punchDeactivateTimer;
    FTimerHandle cooldownTimer;
    FTimerHandle hitTimer;

    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION()
    void OnVerPawn(APawn* pawn);

    UFUNCTION()
    void OnMoveCompleted(FAIRequestID aiID, EPathFollowingResult::Type result);

    UFUNCTION()
    void OnPuchBeginOverlap(
        UPrimitiveComponent* overlappedComponent,
        AActor* otherActor,
        UPrimitiveComponent* otherOverlappedComponent,
        int otherBodyIndex,
        bool fromSweep,
        const FHitResult& sweepResult
    );

    // MOVIMENT I ATAC
    void TryAttackOrChase();
    void StartAttack();
    void FinishAttack();
    void EnableAttack();

    // COLLIDER
    void ActivateColliders();
    void DeactivateColliders();

    // DANY
    void TakeDamage(float _damage);
    void FinishHit();

    // FINAL DE L'ANIMACIO DE MORT
    UFUNCTION()
    void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);
};
