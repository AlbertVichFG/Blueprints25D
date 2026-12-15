#include "MyCharacterCP.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MyGameInstanceCPP.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnemyPunchControllerCPP.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "InputMappingContext.h"
#include "GameFramework/Character.h"
#include "PauseWidgetCPP.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerController.h"
#include "EnemyRangeCPP.h"
#include "Sound/SoundBase.h"

AMyCharacterCP::AMyCharacterCP()
{
    PrimaryActorTick.bCanEverTick = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("MyCamera"));
    Camera->SetupAttachment(RootComponent);

    punchLeftCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Left punch"));
    punchRightCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Right punch"));

    const FAttachmentTransformRules attachmentRules(
        EAttachmentRule::SnapToTarget,
        EAttachmentRule::SnapToTarget,
        EAttachmentRule::KeepWorld,
        false
    );

    punchLeftCollider->SetupAttachment(GetMesh(), TEXT("LeftHand"));
    punchRightCollider->SetupAttachment(GetMesh(), TEXT("RightHand"));

    punchLeftCollider->SetSphereRadius(18.0f);
    punchRightCollider->SetSphereRadius(18.0f);

    // Els NotifyStates controlen quan aquests colliders s'activen.
    punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    punchLeftCollider->SetGenerateOverlapEvents(true);
    punchRightCollider->SetGenerateOverlapEvents(true);

    // Carregar el Widget Blueprint PauseCPP des de Content/UI.
    static ConstructorHelpers::FClassFinder<UPauseWidgetCPP> PauseWidgetBP(
        TEXT("/Game/UI/PauseCPP")
    );

    if (PauseWidgetBP.Succeeded())
    {
        pauseWidgetClass = PauseWidgetBP.Class;
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("NO S'HA TROBAT /Game/UI/PauseCPP"));
    }
}

void AMyCharacterCP::BeginPlay()
{
    Super::BeginPlay();

    APlayerController* PC = Cast<APlayerController>(GetController());

    if (IsValid(PC))
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
        EnableInput(PC);
    }
    
    // Guardar el punt inicial per si encara no s'ha activat cap checkpoint.
    initialSpawnTransform = GetActorTransform();

    // Restringir el personatge al pla Y/Z: X queda bloquejat.
    if (UCharacterMovementComponent* movement = GetCharacterMovement())
    {
        movement->SetPlaneConstraintEnabled(true);
        movement->SetPlaneConstraintNormal(FVector(1.0f, 0.0f, 0.0f));
        movement->SetPlaneConstraintOrigin(GetActorLocation());
        movement->bConstrainToPlane = true;
    }

    APlayerController* playerController = Cast<APlayerController>(Controller);
    if (!IsValid(playerController))
    {
        return;
    }

    if (ULocalPlayer* localPlayer = playerController->GetLocalPlayer())
    {
        UEnhancedInputLocalPlayerSubsystem* subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(localPlayer);

        if (IsValid(subsystem) && IsValid(mappingContext))
        {
            subsystem->AddMappingContext(mappingContext, 0);
        }
    }

    if (IsValid(punchLeftCollider))
    {
        punchLeftCollider->OnComponentBeginOverlap.AddDynamic(
            this, &AMyCharacterCP::OnPuchBeginOverlap
        );
    }

    if (IsValid(punchRightCollider))
    {
        punchRightCollider->OnComponentBeginOverlap.AddDynamic(
            this, &AMyCharacterCP::OnPuchBeginOverlap
        );
    }

    if (IsValid(myUserWidgetClass))
    {
        gameplayWidget = CreateWidget<UMyUserWidget>(playerController, myUserWidgetClass);

        if (IsValid(gameplayWidget))
        {
            gameplayWidget->AddToViewport();

            GetWorld()->GetTimerManager().SetTimer(
                timer, gameplayWidget, &UMyUserWidget::UpdateLifeBar, 0.2f, true
            );

            GetWorld()->GetTimerManager().SetTimer(
                timer2, gameplayWidget, &UMyUserWidget::UpdateCoinsText, 0.2f, true
            );

            GetWorld()->GetTimerManager().SetTimer(
                deathTextTimer, gameplayWidget, &UMyUserWidget::UpdateDeathText, 0.2f, true
            );
        }
    }
}

void AMyCharacterCP::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (GetCharacterMovement() && !GetCharacterMovement()->IsFalling())
    {
        jumping = false;
    }

    // Mantenir l'impuls del Dash només a l'eix Y (2.5D).
    if (isDashing && GetCharacterMovement())
    {
        FVector velocity = GetVelocity();
        velocity.Y = dashDirectionY * dashSpeed;
        GetCharacterMovement()->Velocity = velocity;
    }
}

void AMyCharacterCP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* enhancedComponent =
        Cast<UEnhancedInputComponent>(PlayerInputComponent);

    if (!IsValid(enhancedComponent))
    {
        return;
    }

    if (IsValid(moveAction))
    {
        enhancedComponent->BindAction(moveAction, ETriggerEvent::Triggered, this, &AMyCharacterCP::Move);
        enhancedComponent->BindAction(moveAction, ETriggerEvent::Completed, this, &AMyCharacterCP::StopMove);
    }

    if (IsValid(jumpAction))
        enhancedComponent->BindAction(jumpAction, ETriggerEvent::Started, this, &AMyCharacterCP::Jumping);

    if (IsValid(punchAction))
        enhancedComponent->BindAction(punchAction, ETriggerEvent::Started, this, &AMyCharacterCP::Punch);

    if (IsValid(pauseAction))
        enhancedComponent->BindAction(pauseAction, ETriggerEvent::Started, this, &AMyCharacterCP::Pause);

    if (IsValid(heavyAction))
        enhancedComponent->BindAction(heavyAction, ETriggerEvent::Started, this, &AMyCharacterCP::Heavy);

    if (IsValid(dashAction))
        enhancedComponent->BindAction(dashAction, ETriggerEvent::Started, this, &AMyCharacterCP::Dash);
}

void AMyCharacterCP::Move(const FInputActionValue& value)
{
    if (isAttacking || isReceivingHit || isDashing || death)
    {
        return;
    }

    horizontal = value.Get<float>();
    AddMovementInput(FVector(0.0f, horizontal, 0.0f));

    if (horizontal < 0.0f)
        GetMesh()->SetRelativeRotation(FRotator(0.0f, -270.0f, 0.0f));
    else if (horizontal > 0.0f)
        GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
}

void AMyCharacterCP::StopMove()
{
    horizontal = 0.0f;
}

void AMyCharacterCP::Jumping(const FInputActionValue& value)
{
    if (!isAttacking && !isReceivingHit && !isDashing && !death && combo == 0)
    {
        Jump();
        jumping = true;
    }
}

void AMyCharacterCP::Punch(const FInputActionValue& value)
{
    if (jumping || death || isReceivingHit || isHeavyAttacking || isDashing)
        return;

    // Si no hi ha cap atac actiu, començar el primer cop.
    if (!isAttacking)
    {
        if (!IsValid(punch1Montage))
            return;

        combo = 1;
        comboStage = 1;
        currentAttackDamage = punchDamage;
        isAttacking = true;
        actorsHitThisAttack.Empty();

        StartComboMontage(punch1Montage, 1);
        return;
    }

    // Durant el combo, permetre registrar el següent cop.
    if (combo < 3)
    {
        combo++;
    }
}

void AMyCharacterCP::StartComboMontage(UAnimMontage* montage, int newStage)
{
    if (!IsValid(montage))
    {
        FinishCombo();
        return;
    }

    comboStage = newStage;
    currentAttackDamage = punchDamage;
    actorsHitThisAttack.Empty();

    // Combo 1 i 2 comparteixen so; el tercer cop en té un de diferent.
    pendingAttackSound = (newStage == 3) ? punch3Sound : punchSound;
    const float soundDelay = (newStage == 3) ? punch3SoundDelay : punchSoundDelay;

    GetWorld()->GetTimerManager().ClearTimer(attackSoundTimer);
    if (IsValid(pendingAttackSound))
    {
        if (soundDelay <= 0.0f)
        {
            PlayPendingAttackSound();
        }
        else
        {
            GetWorld()->GetTimerManager().SetTimer(
                attackSoundTimer, this, &AMyCharacterCP::PlayPendingAttackSound, soundDelay, false
            );
        }
    }

    const float duration = PlayAnimMontage(montage);

    if (duration <= 0.0f)
    {
        FinishCombo();
        return;
    }

    GetWorld()->GetTimerManager().ClearTimer(comboTimer);
    GetWorld()->GetTimerManager().SetTimer(
        comboTimer,
        this,
        &AMyCharacterCP::ContinueCombo,
        duration,
        false
    );
}

void AMyCharacterCP::ContinueCombo()
{
    if (death || isReceivingHit)
    {
        FinishCombo();
        return;
    }

    if (comboStage == 1 && combo >= 2)
    {
        if (IsValid(punch2Montage))
        {
            StartComboMontage(punch2Montage, 2);
            return;
        }
    }
    else if (comboStage == 2 && combo >= 3)
    {
        if (IsValid(punch3Montage))
        {
            StartComboMontage(punch3Montage, 3);
            return;
        }
    }

    FinishCombo();
}

void AMyCharacterCP::PlayPendingAttackSound()
{
    if (IsValid(pendingAttackSound))
    {
        UGameplayStatics::PlaySound2D(this, pendingAttackSound);
    }
    pendingAttackSound = nullptr;
}

void AMyCharacterCP::FinishCombo()
{
    GetWorld()->GetTimerManager().ClearTimer(comboTimer);
    combo = 0;
    comboStage = 0;
    isAttacking = false;
    isHeavyAttacking = false;
    currentAttackDamage = 0.0f;
    actorsHitThisAttack.Empty();
}

void AMyCharacterCP::Heavy(const FInputActionValue& value)
{
    if (jumping || death || isReceivingHit || isDashing || !IsValid(heavyMontage))
        return;

    // Heavy pot interrompre un combo, però no un altre Heavy.
    if (isHeavyAttacking)
        return;

    if (isAttacking)
    {
        StopAnimMontage();
        GetWorld()->GetTimerManager().ClearTimer(comboTimer);
    }

    combo = 0;
    comboStage = 0;
    isAttacking = true;
    isHeavyAttacking = true;
    currentAttackDamage = heavyDamage;
    actorsHitThisAttack.Empty();

    GetWorld()->GetTimerManager().ClearTimer(attackSoundTimer);
    pendingAttackSound = heavySound;
    if (IsValid(pendingAttackSound))
    {
        if (heavySoundDelay <= 0.0f)
        {
            PlayPendingAttackSound();
        }
        else
        {
            GetWorld()->GetTimerManager().SetTimer(
                attackSoundTimer, this, &AMyCharacterCP::PlayPendingAttackSound, heavySoundDelay, false
            );
        }
    }

    const float duration = PlayAnimMontage(heavyMontage);

    if (duration <= 0.0f)
    {
        ResetAttackState();
        return;
    }

    GetWorld()->GetTimerManager().ClearTimer(heavyTimer);
    GetWorld()->GetTimerManager().SetTimer(
        heavyTimer,
        this,
        &AMyCharacterCP::FinishHeavyAttack,
        duration,
        false
    );
}

void AMyCharacterCP::FinishHeavyAttack()
{
    ResetAttackState();
}

void AMyCharacterCP::ResetAttackState()
{
    GetWorld()->GetTimerManager().ClearTimer(comboTimer);
    GetWorld()->GetTimerManager().ClearTimer(heavyTimer);

    combo = 0;
    comboStage = 0;
    isAttacking = false;
    isHeavyAttacking = false;
    currentAttackDamage = 0.0f;
    actorsHitThisAttack.Empty();
}

void AMyCharacterCP::Dash(const FInputActionValue& value)
{
    if (death || isReceivingHit || isAttacking || isDashing || !canDash)
        return;

    if (!GetCharacterMovement())
        return;

    // La rotació del Mesh indica cap a quin costat mira el personatge.
    const float meshYaw = FRotator::NormalizeAxis(GetMesh()->GetRelativeRotation().Yaw);
    dashDirectionY = FMath::IsNearlyEqual(meshYaw, -90.0f, 45.0f) ? 1.0f : -1.0f;

    isDashing = true;
    canDash = false;
    horizontal = 0.0f;

    FVector velocity = GetVelocity();
    velocity.X = 0.0f;
    velocity.Y = dashDirectionY * dashSpeed;
    GetCharacterMovement()->Velocity = velocity;

    if (IsValid(dashMontage))
        PlayAnimMontage(dashMontage);

    GetWorld()->GetTimerManager().ClearTimer(dashDurationTimer);
    GetWorld()->GetTimerManager().SetTimer(
        dashDurationTimer,
        this,
        &AMyCharacterCP::FinishDash,
        FMath::Max(0.05f, dashDuration),
        false
    );

    GetWorld()->GetTimerManager().ClearTimer(dashCooldownTimer);
    GetWorld()->GetTimerManager().SetTimer(
        dashCooldownTimer,
        this,
        &AMyCharacterCP::ResetDashCooldown,
        FMath::Max(0.0f, dashCooldown),
        false
    );
}

void AMyCharacterCP::FinishDash()
{
    if (GetCharacterMovement())
    {
        FVector velocity = GetCharacterMovement()->Velocity;
        velocity.Y = 0.0f;
        GetCharacterMovement()->Velocity = velocity;
    }

    isDashing = false;
}

void AMyCharacterCP::ResetDashCooldown()
{
    canDash = true;
}

void AMyCharacterCP::Pause(const FInputActionValue& value)
{
    if (death)
        return;

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!IsValid(PC))
        return;

    // Si el widget ja és visible, no en creem un segon.
    if (IsValid(pauseWidget) && pauseWidget->IsInViewport())
        return;

    // Si s'havia tancat amb Resume, podem crear-lo de nou.
    pauseWidget = nullptr;

    if (!IsValid(pauseWidgetClass))
    {
        UE_LOG(LogTemp, Error, TEXT("PAUSE WIDGET CLASS NO TROBADA"));
        return;
    }

    pauseWidget = CreateWidget<UPauseWidgetCPP>(PC, pauseWidgetClass);
    if (!IsValid(pauseWidget))
    {
        UE_LOG(LogTemp, Error, TEXT("ERROR CREANT PAUSE WIDGET"));
        return;
    }

    pauseWidget->AddToViewport();
    UGameplayStatics::SetGamePaused(GetWorld(), true);

    PC->bShowMouseCursor = true;

    FInputModeUIOnly InputMode;
    InputMode.SetWidgetToFocus(pauseWidget->TakeWidget());
    PC->SetInputMode(InputMode);
}

void AMyCharacterCP::OnPuchBeginOverlap(
    UPrimitiveComponent* overlappedComponent,
    AActor* otherActor,
    UPrimitiveComponent* otherOverlappedComponent,
    int otherBodyIndex,
    bool fromSweep,
    const FHitResult& sweepResult)
{
    if (!isAttacking || currentAttackDamage <= 0.0f ||
        !IsValid(otherActor))
        return;

    AActor* enemy = nullptr;

    AEnemyPunchControllerCPP* meleeEnemy =
        Cast<AEnemyPunchControllerCPP>(otherActor);

    AEnemyRangeCPP* rangedEnemy =
        Cast<AEnemyRangeCPP>(otherActor);

    if (IsValid(meleeEnemy))
    {
        enemy = meleeEnemy;
    }
    else if (IsValid(rangedEnemy))
    {
        enemy = rangedEnemy;
    }

    if (!IsValid(enemy))
        return;

    for (const TWeakObjectPtr<AActor>& alreadyHit : actorsHitThisAttack)
    {
        if (alreadyHit.Get() == enemy)
            return;
    }

    actorsHitThisAttack.Add(enemy);

    if (IsValid(meleeEnemy))
        meleeEnemy->TakeDamage(currentAttackDamage);
    else if (IsValid(rangedEnemy))
        rangedEnemy->TakeDamage(currentAttackDamage);
}

void AMyCharacterCP::ActivateColliders()
{
    if (IsValid(punchLeftCollider))
        punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    if (IsValid(punchRightCollider))
        punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMyCharacterCP::DeactivateColliders()
{
    if (IsValid(punchLeftCollider))
        punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (IsValid(punchRightCollider))
        punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMyCharacterCP::TakeDamage(float _damage)
{
    if (death || isReceivingHit || _damage <= 0.0f)
        return;

    UMyGameInstanceCPP* myGameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (!IsValid(myGameInstance))
        return;

    myGameInstance->life = FMath::Max(
        0.0f,
        myGameInstance->life - _damage
    );

    if (IsValid(gameplayWidget))
        gameplayWidget->UpdateLifeBar();

    if (myGameInstance->life <= 0.0f)
    {
        Die();
        return;
    }

    // El cop interromp el Dash i l'atac actual per evitar superposicions.
    GetWorld()->GetTimerManager().ClearTimer(dashDurationTimer);
    isDashing = false;
    isReceivingHit = true;
    ResetAttackState();
    DeactivateColliders();
    StopAnimMontage();

    APlayerController* pc = Cast<APlayerController>(Controller);

    if (IsValid(pc))
        DisableInput(pc);

    float hitDuration = 0.5f;

    if (IsValid(hitMontage))
    {
        hitDuration = PlayAnimMontage(hitMontage);

        if (hitDuration <= 0.0f)
            hitDuration = hitMontage->GetPlayLength();
    }

    GetWorld()->GetTimerManager().ClearTimer(hitRecoveryTimer);
    GetWorld()->GetTimerManager().SetTimer(
        hitRecoveryTimer,
        this,
        &AMyCharacterCP::RecuperarInputs,
        FMath::Max(0.1f, hitDuration),
        false
    );
}

void AMyCharacterCP::RecuperarInputs()
{
    isReceivingHit = false;

    if (!death)
    {
        APlayerController* pc = Cast<APlayerController>(Controller);

        if (IsValid(pc))
            EnableInput(pc);
    }
}

void AMyCharacterCP::Die()
{
    if (death)
        return;

    death = true;
    horizontal = 0.0f;
    isDashing = false;
    GetWorld()->GetTimerManager().ClearTimer(dashDurationTimer);
    isReceivingHit = false;

    UMyGameInstanceCPP* gameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (IsValid(gameInstance))
    {
        gameInstance->deathCounter++;

        if (IsValid(gameplayWidget))
            gameplayWidget->UpdateDeathText();
    }

    ResetAttackState();
    DeactivateColliders();
    StopAnimMontage();

    GetWorld()->GetTimerManager().ClearTimer(comboTimer);
    GetWorld()->GetTimerManager().ClearTimer(heavyTimer);
    GetWorld()->GetTimerManager().ClearTimer(hitRecoveryTimer);

    if (UCharacterMovementComponent* movement = GetCharacterMovement())
    {
        movement->StopMovementImmediately();
        movement->DisableMovement();
    }

    APlayerController* pc = Cast<APlayerController>(Controller);

    if (IsValid(pc))
        DisableInput(pc);

    GetWorld()->GetTimerManager().ClearTimer(respawnTimer);
    GetWorld()->GetTimerManager().SetTimer(
        respawnTimer,
        this,
        &AMyCharacterCP::Respawn,
        FMath::Max(0.1f, respawnDelay),
        false
    );
}

void AMyCharacterCP::Respawn()
{
    UMyGameInstanceCPP* gameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (!IsValid(gameInstance))
        return;

    // Si hi ha checkpoint, utilitzar-lo; altrament, tornar a l'inici.
    const FTransform respawnTransform = gameInstance->hasCheckpoint
        ? gameInstance->checkpointTransform
        : initialSpawnTransform;

    SetActorTransform(
        respawnTransform,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );

    gameInstance->life = gameInstance->maxLife;

    death = false;
    isReceivingHit = false;
    isDashing = false;
    canDash = true;
    GetWorld()->GetTimerManager().ClearTimer(dashDurationTimer);
    GetWorld()->GetTimerManager().ClearTimer(dashCooldownTimer);
    jumping = false;
    horizontal = 0.0f;

    ResetAttackState();
    DeactivateColliders();
    StopAnimMontage();

    if (UCharacterMovementComponent* movement = GetCharacterMovement())
    {
        movement->StopMovementImmediately();
        movement->SetMovementMode(MOVE_Walking);
        movement->SetPlaneConstraintEnabled(true);
        movement->SetPlaneConstraintNormal(FVector(1.0f, 0.0f, 0.0f));
        movement->SetPlaneConstraintOrigin(GetActorLocation());
    }

    APlayerController* pc = Cast<APlayerController>(Controller);

    if (IsValid(pc))
        EnableInput(pc);

    if (IsValid(gameplayWidget))
    {
        gameplayWidget->UpdateLifeBar();
        gameplayWidget->UpdateCoinsText();
        gameplayWidget->UpdateDeathText();
    }

    UE_LOG(LogTemp, Warning, TEXT("PLAYER RESPAWNED"));
}

bool AMyCharacterCP::Heal(float amount)
{
    if (death || amount <= 0.0f)
        return false;

    UMyGameInstanceCPP* myGameInstance =
        Cast<UMyGameInstanceCPP>(GetGameInstance());

    if (!IsValid(myGameInstance))
        return false;

    float previousLife = myGameInstance->life;

    myGameInstance->life = FMath::Clamp(
        myGameInstance->life + amount,
        0.0f,
        myGameInstance->maxLife
    );

    if (myGameInstance->life <= previousLife)
        return false;

    if (IsValid(gameplayWidget))
        gameplayWidget->UpdateLifeBar();

    UE_LOG(LogTemp, Warning,
        TEXT("PLAYER HEALED: %f / %f"),
        myGameInstance->life,
        myGameInstance->maxLife);

    return true;
}