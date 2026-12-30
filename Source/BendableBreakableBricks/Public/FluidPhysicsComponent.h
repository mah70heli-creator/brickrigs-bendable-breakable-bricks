#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FluidPhysicsComponent.generated.h"

/**
 * Adds fluid/water physics to a brick actor.
 * Tunable density/viscosity; spawns a Niagara fluid system when enabled.
 */
UCLASS(ClassGroup = (Physics), meta = (BlueprintSpawnableComponent))
class BENDABLEBREAKABLEBRICKS_API UFluidPhysicsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFluidPhysicsComponent();

    /** Fluid density (kg/m^3). Water ~1000. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fluid")
    float FluidDensity = 1000.0f;

    /** Fluid viscosity. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fluid")
    float FluidViscosity = 1.0f;

    /** Enable fluid simulation on this brick. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fluid")
    bool bFluidEnabled = true;

    UFUNCTION(BlueprintCallable, Category = "Fluid")
    void EnableFluid(bool bEnable);

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
