#include "BreakableBrick.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Components/StaticMeshComponent.h"

ABreakableBrick::ABreakableBrick()
{
    GeometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));
    RootComponent = GeometryCollection;
}

void ABreakableBrick::BeginPlay()
{
    Super::BeginPlay();
}

void ABreakableBrick::Break(const FVector& Impulse, const FVector& Location)
{
    if (bBroken) return;
    bBroken = true;

    if (GeometryCollection)
    {
        // Trigger Chaos fracture.
        GeometryCollection->SetSimulatePhysics(true);
        GeometryCollection->AddImpulseAtLocation(Impulse, Location);
    }

    // Hide the intact mesh if present.
    if (UStaticMeshComponent* Mesh = FindComponentByClass<UStaticMeshComponent>())
    {
        Mesh->SetVisibility(false, true);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}
