#include "ProjectileCPP.h"

#include "MyCharacterCP.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"

AProjectileCPP::AProjectileCPP()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionSphere = CreateDefaultSubobject<USphereComponent>(
        TEXT("CollisionSphere")
    );

    SetRootComponent(CollisionSphere);

    CollisionSphere->SetSphereRadius(20.0f);

    CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);
    CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    CollisionSphere->SetGenerateOverlapEvents(true);

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(
        TEXT("ProjectileMovement")
    );

    ProjectileMovement->SetUpdatedComponent(CollisionSphere);

    ProjectileMovement->InitialSpeed = ProjectileSpeed;
    ProjectileMovement->MaxSpeed = ProjectileSpeed;
    ProjectileMovement->ProjectileGravityScale = ProjectileGravity;

    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->bInitialVelocityInLocalSpace = false;
    ProjectileMovement->bSweepCollision = true;

    InitialLifeSpan = ProjectileLifeSpan;
}

void AProjectileCPP::BeginPlay()
{
    Super::BeginPlay();

    CollisionSphere->OnComponentBeginOverlap.AddDynamic(
        this,
        &AProjectileCPP::OnProjectileBeginOverlap
    );

    InitialLifeSpan = ProjectileLifeSpan;
}

void AProjectileCPP::SetDamage(float NewDamage)
{
    Damage = FMath::Max(0.0f, NewDamage);
}

void AProjectileCPP::Launch(const FVector& Direction)
{
    if (!IsValid(ProjectileMovement))
        return;

    FVector SafeDirection = Direction;

    // El projectil només es mou pel pla Y/Z.
    SafeDirection.X = 0.0f;
    SafeDirection = SafeDirection.GetSafeNormal();

    if (SafeDirection.IsNearlyZero())
        return;

    ProjectileMovement->Velocity = SafeDirection * ProjectileSpeed;
}

void AProjectileCPP::OnProjectileBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    if (bHasHit || !IsValid(OtherActor))
        return;

    // No col·lisionar amb l'enemic que ha disparat.
    if (OtherActor == GetOwner() || OtherActor == GetInstigator())
        return;

    AMyCharacterCP* Player = Cast<AMyCharacterCP>(OtherActor);

    // Ignorar altres enemics i qualsevol altre actor.
    if (!IsValid(Player))
        return;

    bHasHit = true;

    Player->TakeDamage(Damage);

    const float DirectionY =
        Player->GetActorLocation().Y - GetActorLocation().Y;

    const float KnockbackDirection = DirectionY >= 0.0f ? 1.0f : -1.0f;

    Player->LaunchCharacter(
        FVector(
            0.0f,
            KnockbackDirection * KnockbackStrength,
            KnockbackUp
        ),
        true,
        true
    );

    Destroy();
}