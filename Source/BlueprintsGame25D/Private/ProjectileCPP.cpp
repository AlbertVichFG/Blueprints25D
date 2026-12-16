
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

    CollisionSphere->SetCollisionEnabled(
        ECollisionEnabled::QueryAndPhysics
    );

    CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);

    CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);

    // Col·lisió amb jugador, terra i objectes.
    CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
    CollisionSphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    CollisionSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);

    CollisionSphere->SetGenerateOverlapEvents(false);

    ProjectileMovement =
        CreateDefaultSubobject<UProjectileMovementComponent>(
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

    // Ignorar l'enemic que dispara.
    if (IsValid(GetOwner()))
    {
        CollisionSphere->IgnoreActorWhenMoving(GetOwner(), true);
    }

    CollisionSphere->OnComponentHit.AddDynamic(
        this,
        &AProjectileCPP::OnProjectileHit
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

    // Moviment dins del pla Y/Z.
    SafeDirection.X = 0.0f;
    SafeDirection = SafeDirection.GetSafeNormal();

    if (SafeDirection.IsNearlyZero())
        return;

    ProjectileMovement->Velocity =
        SafeDirection * ProjectileSpeed;
}

void AProjectileCPP::OnProjectileHit(
    UPrimitiveComponent* HitComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    FVector NormalImpulse,
    const FHitResult& Hit
)
{
    if (bHasHit || !IsValid(OtherActor))
        return;

    // No impactar contra l'enemic que dispara.
    if (OtherActor == GetOwner() ||
        OtherActor == GetInstigator())
    {
        return;
    }

    bHasHit = true;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("PROJECTIL: impacte amb %s"),
        *OtherActor->GetName()
    );

    // Comprovar si l'actor impactat és el jugador.
    AMyCharacterCP* Player = Cast<AMyCharacterCP>(OtherActor);

    if (IsValid(Player))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("PROJECTIL: jugador impactat! Dany: %f"),
            Damage
        );

        Player->TakeDamage(Damage);

        const float DirectionY =
            Player->GetActorLocation().Y - GetActorLocation().Y;

        const float KnockbackDirection =
            DirectionY >= 0.0f ? 1.0f : -1.0f;

        Player->LaunchCharacter(
            FVector(
                0.0f,
                KnockbackDirection * KnockbackStrength,
                KnockbackUp
            ),
            true,
            true
        );
    }
    else
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("PROJECTIL: impacte amb un objecte que no es el jugador")
        );
    }

    DestroyProjectile();
}

void AProjectileCPP::DestroyProjectile()
{
    if (IsValid(ProjectileMovement))
    {
        ProjectileMovement->StopMovementImmediately();
        ProjectileMovement->Deactivate();
    }

    if (IsValid(CollisionSphere))
    {
        CollisionSphere->SetCollisionEnabled(
            ECollisionEnabled::NoCollision
        );
    }

    Destroy();
}
