#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BendableBrick.generated.h"

/**
 * A brick that bends/deforms under load instead of snapping.
 * Uses a soft-body / spring-like response on its mesh.
 */
UCLASS(Blueprintable, BlueprintType)
class BENDABLEBREAKABLEBRICKS_API ABendableBrick : public AActor
{
    GENERATED_BODY()

public:
    ABendableBrick();

    virtual void Tick(float DeltaSeconds) override;

    /** Current bend amount (0 = straight, 1 = fully bent). */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Bend")
    float BendAmount = 0.0f;

    /** How easily the brick bends. Higher = softer. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float BendStiffness = 2.0f;

    /** Max bend before it becomes a breakable brick. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float MaxBend = 0.85f;

    /** Restore speed when load is removed. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend")
    float RestoreSpeed = 4.0f;

    /** Called when bend exceeds MaxBend; override to fracture. */
    UFUNCTION(BlueprintImplementableEvent, Category = "Bend")
    void OnBendLimitReached();

protected:
    virtual void BeginPlay() override;

    /** Apply a force that bends the brick. */
    UFUNCTION(BlueprintCallable, Category = "Bend")
    void ApplyBendForce(const FVector& Force, const FVector& Location);

    /** Reset bend to zero. */
    UFUNCTION(BlueprintCallable, Category = "Bend")
    void ResetBend();

private:
    FVector AccumulatedForce = FVector::ZeroVector;
    float LoadTimer = 0.0f;
};
