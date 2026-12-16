
#include "EnemyRangeCPP.h"

#include "ProjectileCPP.h"
#include "MyCharacterCP.h"

#include "Components/SphereComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Components/ArrowComponent.h"

AEnemyRangeCPP::AEnemyRangeCPP()
{
    PrimaryActorTick.bCanEverTick = true;

    DetectionZone = CreateDefaultSubobject<USphereComponent>(
        TEXT("DetectionSphereCPP")
    );

    DetectionZone->SetupAttachment(GetRootComponent());
    DetectionZone->SetSphereRadius(DetectionRadius);

    DetectionZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    DetectionZone->SetCollisionObjectType(ECC_WorldDynamic);
    DetectionZone->SetCollisionResponseToAllChannels(ECR_Ignore);
    DetectionZone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    DetectionZone->SetGenerateOverlapEvents(true);

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->DisableMovement();
        Movement->bOrientRotationToMovement = false;
        Movement->bUseControllerDesiredRotation = false;
    }

    bUseControllerRotationYaw = false;
}

void AEnemyRangeCPP::BeginPlay()
{
    Super::BeginPlay();

    if (!IsValid(DetectionZone))
    {
        UE_LOG(LogTemp, Error, TEXT("EnemyRange: DetectionZone no existe!"));
        return;
    }

    DetectionZone->SetSphereRadius(DetectionRadius);

    DetectionZone->OnComponentBeginOverlap.AddDynamic(
        this,
        &AEnemyRangeCPP::OnDetectionBeginOverlap
    );

    DetectionZone->OnComponentEndOverlap.AddDynamic(
        this,
        &AEnemyRangeCPP::OnDetectionEndOverlap
    );

    FindProjectileSpawnPoint();
}

void AEnemyRangeCPP::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsDead || !IsValid(TargetPlayer))
        return;

    FacePlayer();

    if (!bIsAttacking && !bIsReceivingHit)
    {
        TryAttack();
    }
}

void AEnemyRangeCPP::FindProjectileSpawnPoint()
{
    ProjectileSpawnPoint = nullptr;

    TArray<UArrowComponent*> ArrowComponents;
    GetComponents<UArrowComponent>(ArrowComponents);

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("EnemyRange: ArrowComponents trobats: %d"),
        ArrowComponents.Num()
    );

    for (UArrowComponent* Component : ArrowComponents)
    {
        if (!IsValid(Component))
            continue;

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Arrow trobat: %s"),
            *Component->GetName()
        );

        if (Component->GetName().Contains(TEXT("ProjectilSpawnPoint")))
        {
            ProjectileSpawnPoint = Component;

            UE_LOG(
                LogTemp,
                Warning,
                TEXT("ProjectileSpawnPoint assignat correctament!")
            );

            return;
        }
    }

    UE_LOG(
        LogTemp,
        Error,
        TEXT("ERROR: No s'ha trobat ProjectileSpawnPoint")
    );
}

void AEnemyRangeCPP::OnDetectionBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    if (bIsDead || !IsValid(OtherActor))
        return;

    AMyCharacterCP* Player = Cast<AMyCharacterCP>(OtherActor);

    if (!IsValid(Player))
        return;

    TargetPlayer = Player;

    TryAttack();
}

void AEnemyRangeCPP::OnDetectionEndOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex
)
{
    if (OtherActor != TargetPlayer)
        return;

    TargetPlayer = nullptr;

    GetWorldTimerManager().ClearTimer(AttackTimer);
    GetWorldTimerManager().ClearTimer(ThrowTimer);

    bIsAttacking = false;
}

void AEnemyRangeCPP::TryAttack()
{
    if (bIsDead || bIsAttacking || bIsReceivingHit ||
        !IsValid(TargetPlayer))
    {
        return;
    }

    FVector DistanceVector =
        TargetPlayer->GetActorLocation() - GetActorLocation();

    // Pla 2.5D: ignorem l'eix X.
    DistanceVector.X = 0.0f;

    if (DistanceVector.Size() <= AttackRange)
    {
        StartAttack();
    }
}

void AEnemyRangeCPP::StartAttack()
{
    if (bIsDead || bIsAttacking || !IsValid(TargetPlayer))
        return;

    bIsAttacking = true;

    float MontageDuration = 1.0f;

    if (IsValid(ThrowMontage))
    {
        MontageDuration = PlayAnimMontage(ThrowMontage);

        if (MontageDuration <= 0.0f)
            MontageDuration = 1.0f;
    }

    GetWorldTimerManager().SetTimer(
        ThrowTimer,
        this,
        &AEnemyRangeCPP::FireProjectile,
        ThrowDelay,
        false
    );

    GetWorldTimerManager().SetTimer(
        AttackTimer,
        this,
        &AEnemyRangeCPP::FinishAttack,
        FMath::Max(MontageDuration, AttackCooldown),
        false
    );
}

void AEnemyRangeCPP::FireProjectile()
{
    UE_LOG(LogTemp, Warning, TEXT("=== FIRE PROJECTILE: INICI ==="));

    if (bIsDead || !IsValid(TargetPlayer) || !IsValid(ProjectileClass))
    {
        UE_LOG(LogTemp, Error, TEXT("FireProjectile: Falta TargetPlayer o ProjectileClass"));
        return;
    }

    if (!IsValid(ProjectileSpawnPoint))
    {
        UE_LOG(LogTemp, Warning, TEXT("Tornant a buscar ProjectileSpawnPoint..."));
        FindProjectileSpawnPoint();
    }

    if (!IsValid(ProjectileSpawnPoint))
    {
        UE_LOG(LogTemp, Error, TEXT("FireProjectile: ProjectileSpawnPoint no trobat"));
        return;
    }

    FVector SpawnLocation =
    ProjectileSpawnPoint->GetComponentLocation();

    SpawnLocation.X = 80010,664157;

    FVector Direction =
        TargetPlayer->GetActorLocation() - SpawnLocation;

    // Moviment dins del pla Y/Z.
    Direction.X = 0.0f;
    Direction = Direction.GetSafeNormal();

    if (Direction.IsNearlyZero())
    {
        UE_LOG(LogTemp, Error, TEXT("FireProjectile: Direccio zero"));
        return;
    }

    FRotator SpawnRotation = Direction.Rotation();

    FActorSpawnParameters SpawnParams;

    SpawnParams.Owner = this;
    SpawnParams.Instigator = this;

    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    if (!GetWorld())
    {
        UE_LOG(LogTemp, Error, TEXT("FireProjectile: World no valid"));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("Intentant crear projectil..."));

    AProjectileCPP* Projectile =
        GetWorld()->SpawnActor<AProjectileCPP>(
            ProjectileClass,
            SpawnLocation,
            SpawnRotation,
            SpawnParams
        );

    if (!IsValid(Projectile))
    {
        UE_LOG(LogTemp, Error, TEXT("FireProjectile: SpawnActor ha fallat"));
        return;
    }

    Projectile->SetDamage(ProjectileDamage);
    Projectile->SetOwner(this);
    Projectile->SetInstigator(this);
    Projectile->Launch(Direction);

    UE_LOG(LogTemp, Warning, TEXT("PROJECTIL CREAT CORRECTAMENT!"));
    UE_LOG(LogTemp, Warning, TEXT("=== FIRE PROJECTILE: FINAL ==="));
}

void AEnemyRangeCPP::FinishAttack()
{
    bIsAttacking = false;

    if (IsValid(TargetPlayer) && !bIsDead)
    {
        TryAttack();
    }
}

void AEnemyRangeCPP::FacePlayer()
{
    if (!IsValid(TargetPlayer))
        return;

    const float DirectionY =
        TargetPlayer->GetActorLocation().Y - GetActorLocation().Y;

    FRotator NewRotation = GetActorRotation();

    NewRotation.Yaw = DirectionY >= 0.0f
        ? FacePositiveYaw
        : FaceNegativeYaw;

    SetActorRotation(NewRotation);
}

void AEnemyRangeCPP::TakeDamage(float DamageAmount)
{
    if (bIsDead || DamageAmount <= 0.0f)
        return;

    EnemyHealth -= DamageAmount;

    if (EnemyHealth <= 0.0f)
    {
        Die();
        return;
    }

    bIsReceivingHit = true;
    bIsAttacking = false;

    GetWorldTimerManager().ClearTimer(AttackTimer);
    GetWorldTimerManager().ClearTimer(ThrowTimer);

    StopAnimMontage();

    float HitDuration = 0.5f;

    if (IsValid(HitMontage))
    {
        HitDuration = PlayAnimMontage(HitMontage);

        if (HitDuration <= 0.0f)
            HitDuration = 0.5f;
    }

    GetWorldTimerManager().SetTimer(
        HitTimer,
        this,
        &AEnemyRangeCPP::FinishHit,
        HitDuration,
        false
    );
}

void AEnemyRangeCPP::FinishHit()
{
    bIsReceivingHit = false;

    if (IsValid(TargetPlayer) && !bIsDead)
    {
        TryAttack();
    }
}

void AEnemyRangeCPP::Die()
{
    if (bIsDead)
        return;

    bIsDead = true;
    TargetPlayer = nullptr;

    GetWorldTimerManager().ClearAllTimersForObject(this);

    if (IsValid(DetectionZone))
    {
        DetectionZone->SetCollisionEnabled(
            ECollisionEnabled::NoCollision
        );
    }

    if (UCharacterMovementComponent* Movement = GetCharacterMovement())
    {
        Movement->DisableMovement();
    }

    if (IsValid(GetCapsuleComponent()))
    {
        GetCapsuleComponent()->SetCollisionEnabled(
            ECollisionEnabled::NoCollision
        );
    }

    StopAnimMontage();

    float DeathDuration = 1.5f;

    if (IsValid(DeathMontage))
    {
        DeathDuration = PlayAnimMontage(DeathMontage);

        if (DeathDuration <= 0.0f)
            DeathDuration = 1.5f;
    }

    SetLifeSpan(DeathDuration + 0.2f);
}
