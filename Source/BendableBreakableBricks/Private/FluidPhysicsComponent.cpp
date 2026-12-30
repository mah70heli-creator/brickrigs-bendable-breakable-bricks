#include "FluidPhysicsComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

UFluidPhysicsComponent::UFluidPhysicsComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UFluidPhysicsComponent::BeginPlay()
{
    Super::BeginPlay();
    EnableFluid(bFluidEnabled);
}

void UFluidPhysicsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!bFluidEnabled) return;

    // Apply buoyancy-ish force to the owning actor based on fluid density.
    if (AActor* Owner = GetOwner())
    {
        if (UPrimitiveComponent* Prim = Owner->FindComponentByClass<UPrimitiveComponent>())
        {
            // Simple buoyancy: upward force proportional to submerged volume proxy.
            float Buoyancy = FluidDensity * 9.81f * 0.05f;
            Prim->AddForce(FVector(0.0f, 0.0f, Buoyancy));
        }
    }
}

void UFluidPhysicsComponent::EnableFluid(bool bEnable)
{
    bFluidEnabled = bEnable;
}
