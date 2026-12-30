#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpawnMenuInputComponent.generated.h"

class USpawnMenuWidget;

/**
 * Binds F6 to toggle the spawn menu. Attach to the player pawn/controller.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class BENDABLEBREAKABLEBRICKS_API USpawnMenuInputComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USpawnMenuInputComponent();

    /** Widget class to create for the spawn menu. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpawnMenu")
    TSubclassOf<USpawnMenuWidget> SpawnMenuClass;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    USpawnMenuWidget* MenuInstance = nullptr;

    void OnTogglePressed();
};
