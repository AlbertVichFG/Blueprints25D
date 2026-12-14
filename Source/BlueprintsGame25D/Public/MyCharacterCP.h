#pragma once

#include "CoreMinimal.h"
#include "MyUserWidget.h"
#include "GameFramework/Character.h"
#include "MyCharacterCP.generated.h"

class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UAnimMontage;
class AEnemyPunchControllerCPP;
class USphereComponent;

struct FInputActionValue;

UCLASS()
class BLUEPRINTSGAME25D_API AMyCharacterCP : public ACharacter
{
    GENERATED_BODY()

public:
    AMyCharacterCP();

    // COMBAT
    UPROPERTY(EditAnywhere, Category = Combat)
    float punchDamage = 10.0f;

    UPROPERTY(EditAnywhere, Category = Combat)
    float heavyDamage = 25.0f;

    float currentAttackDamage = 0.0f;

    bool isAttacking = false;
    bool isHeavyAttacking = false;
    bool isReceivingHit = false;

protected:
    virtual void BeginPlay() override;

public:
    // ESTATS
    int combo = 0;
    int comboStage = 0;
    bool jumping = false;
    float horizontal = 0.0f;
    bool death = false;

    // DASH
    UPROPERTY(EditAnywhere, Category = "Dash")
    float dashSpeed = 1200.0f;

    UPROPERTY(EditAnywhere, Category = "Dash")
    float dashDuration = 0.18f;

    UPROPERTY(EditAnywhere, Category = "Dash")
    float dashCooldown = 0.7f;

    bool isDashing = false;
    bool canDash = true;
    float dashDirectionY = 1.0f;
    FTimerHandle dashDurationTimer;
    FTimerHandle dashCooldownTimer;

    void FinishDash();
    void ResetDashCooldown();

    // TIMERS
    FTimerHandle comboTimer;
    FTimerHandle heavyTimer;
    FTimerHandle hitRecoveryTimer;
    FTimerHandle timer;
    FTimerHandle timer2;

    // RESPAWN
    UPROPERTY(EditAnywhere, Category = "Respawn")
    float respawnDelay = 1.5f;

    FTransform initialSpawnTransform;
    FTimerHandle respawnTimer;
    FTimerHandle deathTextTimer;

    void Die();
    void Respawn();

    bool Heal(float amount);

    // COMPONENTS
    UPROPERTY(EditAnywhere, Category = Components)
    UCameraComponent* Camera;

    UPROPERTY(EditAnywhere, Category = Components)
    USphereComponent* punchLeftCollider;

    UPROPERTY(EditAnywhere, Category = Components)
    USphereComponent* punchRightCollider;

    // INPUT
    UPROPERTY(EditAnywhere, Category = Input)
    UInputMappingContext* mappingContext;

    UPROPERTY(EditAnywhere, Category = Input)
    UInputAction* moveAction;

    UPROPERTY(EditAnywhere, Category = Input)
    UInputAction* jumpAction;

    UPROPERTY(EditAnywhere, Category = Input)
    UInputAction* punchAction;

    UPROPERTY(EditAnywhere, Category = Input)
    UInputAction* heavyAction;

    UPROPERTY(EditAnywhere, Category = Input)
    UInputAction* dashAction;

    UPROPERTY(EditAnywhere, Category = Input)
    UInputAction* pauseAction;

    // ANIMACIONS
    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* punch1Montage;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* punch2Montage;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* punch3Montage;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* heavyMontage;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* hitMontage;

    UPROPERTY(EditAnywhere, Category = Animations)
    UAnimMontage* dashMontage;

    // UI
    UPROPERTY(EditAnywhere, Category = UI)
    TSubclassOf<UMyUserWidget> myUserWidgetClass;

    UPROPERTY(EditAnywhere, Category = UI)
    UMyUserWidget* gameplayWidget;

    // ACTOR
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // MOVIMENT
    void Move(const FInputActionValue& value);
    void StopMove();
    void Jumping(const FInputActionValue& value);

    // COMBAT
    void Punch(const FInputActionValue& value);
    void ContinueCombo();
    void Heavy(const FInputActionValue& value);
    void FinishHeavyAttack();
    void FinishCombo();

    void Dash(const FInputActionValue& value);
    void Pause(const FInputActionValue& value);

    // COLLIDERS: els activa/desactiva el PunchNotifyState
    UFUNCTION()
    void OnPuchBeginOverlap(
        UPrimitiveComponent* overlappedComponent,
        AActor* otherActor,
        UPrimitiveComponent* otherOverlappedComponent,
        int otherBodyIndex,
        bool fromSweep,
        const FHitResult& sweepResult
    );

    void ActivateColliders();
    void DeactivateColliders();

    // DANY I INPUTS
    void TakeDamage(float damage);
    void RecuperarInputs();

private:
    // Evita que el mateix enemic rebi diversos cops en un sol atac.
    TArray<TWeakObjectPtr<AActor>> actorsHitThisAttack;

    void StartComboMontage(UAnimMontage* montage, int newStage);
    void ResetAttackState();
};
