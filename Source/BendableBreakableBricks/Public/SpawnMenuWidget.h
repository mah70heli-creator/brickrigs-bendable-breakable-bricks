#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SpawnMenuWidget.generated.h"

/**
 * In-game spawn menu. Toggled by F6.
 */
UCLASS(Blueprintable, BlueprintType)
class BENDABLEBREAKABLEBRICKS_API USpawnMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    /** Show/hide the menu. */
    UFUNCTION(BlueprintCallable, Category = "SpawnMenu")
    void Toggle();

    UPROPERTY(BlueprintReadWrite, Category = "SpawnMenu")
    bool bIsOpen = false;

protected:
    /** Spawn a brick by class name from the menu. */
    UFUNCTION(BlueprintCallable, Category = "SpawnMenu")
    void SpawnBrick(TSubclassOf<AActor> BrickClass, const FVector& Location);
};
