#include "BendableBrick.h"
#include "Components/StaticMeshComponent.h"

ABendableBrick::ABendableBrick()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ABendableBrick::BeginPlay()
{
    Super::BeginPlay();
}

void ABendableBrick::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // Decay accumulated force over time (load removed -> restore).
    AccumulatedForce = FMath::VInterpTo(AccumulatedForce, FVector::ZeroVector, DeltaSeconds, RestoreSpeed);

    // Bend amount driven by accumulated force magnitude.
    float TargetBend = FMath::Clamp(AccumulatedForce.Size() / (BendStiffness * 1000.0f), 0.0f, MaxBend);
    BendAmount = FMath::FInterpTo(BendAmount, TargetBend, DeltaSeconds, RestoreSpeed);

    // Apply visual deformation to the mesh (scale proxy for bend).
    if (UStaticMeshComponent* Mesh = FindComponentByClass<UStaticMeshComponent>())
    {
        FVector Scale = FVector(1.0f, 1.0f + BendAmount * 0.15f, 1.0f - BendAmount * 0.1f);
        Mesh->SetRelativeScale3D(Scale);
    }
}

void ABendableBrick::ApplyBendForce(const FVector& Force, const FVector& Location)
{
    AccumulatedForce += Force;
    if (BendAmount >= MaxBend)
    {
        // Exceeded bend limit -> should break; notify (handled by BreakableBrick subclass path).
        OnBendLimitReached();
    }
}

void ABendableBrick::ResetBend()
{
    BendAmount = 0.0f;
    AccumulatedForce = FVector::ZeroVector;
    if (UStaticMeshComponent* Mesh = FindComponentByClass<UStaticMeshComponent>())
    {
        Mesh->SetRelativeScale3D(FVector::OneVector);
    }
}

void ABendableBrick::OnBendLimitReached_Implementation()
{
    // Default: do nothing; override in Blueprint/C++ to spawn broken pieces.
}
