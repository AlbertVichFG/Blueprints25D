#include "EnemyPunchControllerCPP.h"

#include "MyCharacterCP.h"
#include "AIController.h"
#include "Perception/PawnSensingComponent.h"
#include "Components/SphereComponent.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

AEnemyPunchControllerCPP::AEnemyPunchControllerCPP()
{
    PrimaryActorTick.bCanEverTick = true;

    pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));

    punchLeftCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Left punch"));
    punchLeftCollider->SetupAttachment(GetMesh(), TEXT("LeftHand"));
    punchLeftCollider->SetSphereRadius(30.0f);
    punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    punchLeftCollider->SetGenerateOverlapEvents(true);
    punchLeftCollider->SetCollisionResponseToAllChannels(ECR_Ignore);
    punchLeftCollider->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    targetPlayer = nullptr;
}

void AEnemyPunchControllerCPP::BeginPlay()
{
    Super::BeginPlay();

    health = maxHealth;
    isDead = false;

    if (IsValid(pawnSensing))
    {
        pawnSensing->OnSeePawn.AddDynamic(this, &AEnemyPunchControllerCPP::OnVerPawn);
    }

    AAIController* aiController = Cast<AAIController>(GetController());

    if (IsValid(aiController))
    {
        aiController->ReceiveMoveCompleted.AddDynamic(this, &AEnemyPunchControllerCPP::OnMoveCompleted);
    }

    if (IsValid(punchLeftCollider))
    {
        punchLeftCollider->OnComponentBeginOverlap.AddDynamic(
            this, &AEnemyPunchControllerCPP::OnPuchBeginOverlap
        );
    }

    DeactivateColliders();
}

void AEnemyPunchControllerCPP::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (isDead)
        return;

    // Mantenir la mateixa orientacio durant tot l'atac.
    if (isAttacking)
    {
        SetActorRotation(attackRotation);
        return;
    }

    if (!IsValid(targetPlayer) || isReceivingHit)
        return;

    const float distance = FVector::Dist(GetActorLocation(), targetPlayer->GetActorLocation());
    AAIController* aiController = Cast<AAIController>(GetController());

    if (!IsValid(aiController))
        return;

    if (distance <= attackRange)
    {
        if (isMovingToTarget)
        {
            aiController->StopMovement();
            isMovingToTarget = false;
        }

        if (canAttack)
            StartAttack();
    }
    else if (!isMovingToTarget)
    {
        TryAttackOrChase();
    }
}

void AEnemyPunchControllerCPP::OnVerPawn(APawn* pawn)
{
    if (isDead)
        return;

    AMyCharacterCP* player = Cast<AMyCharacterCP>(pawn);

    if (IsValid(player))
    {
        targetPlayer = player;
        TryAttackOrChase();
    }
}

void AEnemyPunchControllerCPP::TryAttackOrChase()
{
    if (isDead || isAttacking || isReceivingHit || !IsValid(targetPlayer))
        return;

    AAIController* aiController = Cast<AAIController>(GetController());

    if (!IsValid(aiController))
        return;

    const float distance = FVector::Dist(GetActorLocation(), targetPlayer->GetActorLocation());

    if (distance <= attackRange)
    {
        if (isMovingToTarget)
        {
            aiController->StopMovement();
            isMovingToTarget = false;
        }

        if (canAttack)
            StartAttack();

        return;
    }

    if (isMovingToTarget)
        return;

    const EPathFollowingRequestResult::Type moveResult =
        aiController->MoveToActor(targetPlayer, attackRange * 0.8f);

    isMovingToTarget = (moveResult == EPathFollowingRequestResult::RequestSuccessful);
}

void AEnemyPunchControllerCPP::OnMoveCompleted(FAIRequestID aiID, EPathFollowingResult::Type result)
{
    // No cridar TryAttackOrChase aqui: evitar recursio i stack overflow.
    isMovingToTarget = false;
}

void AEnemyPunchControllerCPP::StartAttack()
{
    if (isDead || isAttacking || isReceivingHit || !canAttack)
        return;

    if (!IsValid(punchMontage))
    {
        UE_LOG(LogTemp, Error, TEXT("ENEMY: PUNCH MONTAGE NO ASSIGNAT"));
        return;
    }

    AAIController* aiController = Cast<AAIController>(GetController());
    if (IsValid(aiController))
        aiController->StopMovement();

    isMovingToTarget = false;
    attackRotation = GetActorRotation();
    isAttacking = true;
    canAttack = false;
    hasHitPlayer = false;

    const float montageDuration = PlayAnimMontage(punchMontage);

    if (montageDuration <= 0.0f)
    {
        isAttacking = false;
        canAttack = true;
        return;
    }

    GetWorld()->GetTimerManager().ClearTimer(attackTimer);
    GetWorld()->GetTimerManager().SetTimer(
        attackTimer, this, &AEnemyPunchControllerCPP::FinishAttack, montageDuration, false
    );

    GetWorld()->GetTimerManager().SetTimer(
        punchActivateTimer, this, &AEnemyPunchControllerCPP::ActivateColliders, punchHitDelay, false
    );
}

void AEnemyPunchControllerCPP::ActivateColliders()
{
    if (isDead || !isAttacking || !IsValid(punchLeftCollider))
        return;

    punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    GetWorld()->GetTimerManager().SetTimer(
        punchDeactivateTimer, this, &AEnemyPunchControllerCPP::DeactivateColliders,
        punchHitDuration, false
    );
}

void AEnemyPunchControllerCPP::DeactivateColliders()
{
    if (IsValid(punchLeftCollider))
        punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemyPunchControllerCPP::OnPuchBeginOverlap(
    UPrimitiveComponent* overlappedComponent,
    AActor* otherActor,
    UPrimitiveComponent* otherOverlappedComponent,
    int otherBodyIndex,
    bool fromSweep,
    const FHitResult& sweepResult)
{
    if (isDead || !isAttacking || hasHitPlayer)
        return;

    AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);

    if (IsValid(player))
    {
        hasHitPlayer = true;
        player->TakeDamage(damage);
    }
}

void AEnemyPunchControllerCPP::FinishAttack()
{
    DeactivateColliders();
    isAttacking = false;

    if (isDead)
        return;

    GetWorld()->GetTimerManager().SetTimer(
        cooldownTimer, this, &AEnemyPunchControllerCPP::EnableAttack, attackCooldown, false
    );
}

void AEnemyPunchControllerCPP::EnableAttack()
{
    if (isDead)
        return;

    canAttack = true;
    TryAttackOrChase();
}

void AEnemyPunchControllerCPP::TakeDamage(float _damage)
{
    if (isDead || _damage <= 0.0f)
        return;

    health = FMath::Max(0.0f, health - _damage);
    UE_LOG(LogTemp, Warning, TEXT("ENEMY HEALTH: %f"), health);

    if (health <= 0.0f)
    {
        isDead = true;
        isAttacking = false;
        canAttack = false;
        isReceivingHit = false;

        GetWorld()->GetTimerManager().ClearAllTimersForObject(this);

        if (AAIController* aiController = Cast<AAIController>(GetController()))
            aiController->StopMovement();

        if (GetCharacterMovement())
            GetCharacterMovement()->DisableMovement();

        DeactivateColliders();
        SetActorEnableCollision(false);
        StopAnimMontage();

        if (!IsValid(deathMontage))
        {
            UE_LOG(LogTemp, Error, TEXT("ENEMY: DEATH MONTAGE NO ASSIGNAT"));
            SetLifeSpan(3.0f);
            return;
        }

        const float deathDuration = PlayAnimMontage(deathMontage);

        if (deathDuration <= 0.0f)
        {
            UE_LOG(LogTemp, Error, TEXT("ENEMY: NO S'HA POGUT REPRODUIR EL DEATH MONTAGE"));
            SetLifeSpan(3.0f);
            return;
        }

        if (USkeletalMeshComponent* mesh = GetMesh())
        {
            if (UAnimInstance* animInstance = mesh->GetAnimInstance())
            {
                FOnMontageEnded endDelegate;
                endDelegate.BindUObject(this, &AEnemyPunchControllerCPP::OnDeathMontageEnded);
                animInstance->Montage_SetEndDelegate(endDelegate, deathMontage);
            }
            else
            {
                SetLifeSpan(deathDuration + 0.2f);
            }
        }
        else
        {
            SetLifeSpan(deathDuration + 0.2f);
        }

        return;
    }

    // Hit interromp l'atac per evitar que dos Montages se superposin.
    isReceivingHit = true;
    isAttacking = false;
    canAttack = false;

    GetWorld()->GetTimerManager().ClearTimer(attackTimer);
    GetWorld()->GetTimerManager().ClearTimer(punchActivateTimer);
    GetWorld()->GetTimerManager().ClearTimer(punchDeactivateTimer);

    if (AAIController* aiController = Cast<AAIController>(GetController()))
        aiController->StopMovement();

    DeactivateColliders();
    StopAnimMontage();

    float hitDuration = 0.5f;

    if (IsValid(hitMontage))
    {
        hitDuration = PlayAnimMontage(hitMontage);
        if (hitDuration <= 0.0f)
            hitDuration = hitMontage->GetPlayLength();
    }

    GetWorld()->GetTimerManager().SetTimer(
        hitTimer, this, &AEnemyPunchControllerCPP::FinishHit, FMath::Max(0.1f, hitDuration), false
    );
}

void AEnemyPunchControllerCPP::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    if (Montage != deathMontage || !isDead)
        return;

    Destroy();
}

void AEnemyPunchControllerCPP::FinishHit()
{
    if (isDead)
        return;

    isReceivingHit = false;
    canAttack = true;
    TryAttackOrChase();
}

void AEnemyPunchControllerCPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}
