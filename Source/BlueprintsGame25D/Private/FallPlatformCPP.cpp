
#include "FallPlatformCPP.h"

#include "MyCharacterCP.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"

AFallPlatformCPP::AFallPlatformCPP()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AFallPlatformCPP::BeginPlay()
{
    Super::BeginPlay();

    // Recuperar els components que ja existeixen al Blueprint
    fallTrigger = FindComponentByClass<UBoxComponent>();
    fallMesh = FindComponentByClass<UStaticMeshComponent>();

    if (IsValid(fallTrigger))
    {
        fallTrigger->OnComponentBeginOverlap.AddDynamic(
            this,
            &AFallPlatformCPP::OnPlatformOverlap
        );
    }
    else
    {
        UE_LOG(LogTemp, Error,
            TEXT("FALL PLATFORM: No s'ha trobat el Trigger"));
    }

    if (!IsValid(fallMesh))
    {
        UE_LOG(LogTemp, Error,
            TEXT("FALL PLATFORM: No s'ha trobat el Static Mesh"));
    }
}

void AFallPlatformCPP::OnPlatformOverlap(
    UPrimitiveComponent* overlappedComponent,
    AActor* otherActor,
    UPrimitiveComponent* otherComponent,
    int32 otherBodyIndex,
    bool fromSweep,
    const FHitResult& sweepResult)
{
    AMyCharacterCP* player = Cast<AMyCharacterCP>(otherActor);

    if (!IsValid(player))
        return;

    if (player->death || hasFallen)
        return;

    hasFallen = true;

    GetWorld()->GetTimerManager().SetTimer(
        fallTimer,
        this,
        &AFallPlatformCPP::Fall,
        FMath::Max(0.0f, fallDelay),
        false
    );
}

void AFallPlatformCPP::Fall()
{
    if (!IsValid(fallMesh))
        return;

    // Amagar plataforma
    fallMesh->SetHiddenInGame(true);

    // Desactivar col·lisió
    fallMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    // Programar reaparició
    GetWorld()->GetTimerManager().SetTimer(
        respawnTimer,
        this,
        &AFallPlatformCPP::RespawnPlatform,
        FMath::Max(0.0f, respawnDelay),
        false
    );
}

void AFallPlatformCPP::RespawnPlatform()
{
    if (!IsValid(fallMesh))
        return;

    // Tornar a mostrar plataforma
    fallMesh->SetHiddenInGame(false);

    // Recuperar col·lisió
    fallMesh->SetCollisionEnabled(
        ECollisionEnabled::QueryAndPhysics
    );

    // Permetre tornar-la a activar
    hasFallen = false;
}
