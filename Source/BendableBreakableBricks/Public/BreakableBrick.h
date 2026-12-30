#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BreakableBrick.generated.h"

class UGeometryCollectionComponent;

/**
 * A brick that fractures into pieces on impact using Chaos Geometry Collection.
 */
UCLASS(Blueprintable, BlueprintType)
class BENDABLEBREAKABLEBRICKS_API ABreakableBrick : public AActor
{
    GENERATED_BODY()

public:
    ABreakableBrick();

    /** Impulse threshold to trigger break. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Break")
    float BreakImpulseThreshold = 500.0f;

    /** Whether the brick has already broken. */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Break")
    bool bBroken = false;

    /** Force the brick to break now. */
    UFUNCTION(BlueprintCallable, Category = "Break")
    void Break(const FVector& Impulse, const FVector& Location);

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Break")
    UGeometryCollectionComponent* GeometryCollection = nullptr;
};
