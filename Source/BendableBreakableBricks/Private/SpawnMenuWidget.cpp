#include "SpawnMenuWidget.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

void USpawnMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SetVisibility(ESlateVisibility::Collapsed);
}

void USpawnMenuWidget::Toggle()
{
    bIsOpen = !bIsOpen;
    SetVisibility(bIsOpen ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

    if (APlayerController* PC = GetOwningPlayer())
    {
        if (bIsOpen)
        {
            PC->SetInputMode(FInputModeUIOnly());
            PC->bShowMouseCursor = true;
        }
        else
        {
            PC->SetInputMode(FInputModeGameOnly());
            PC->bShowMouseCursor = false;
        }
    }
}

void USpawnMenuWidget::SpawnBrick(TSubclassOf<AActor> BrickClass, const FVector& Location)
{
    if (!BrickClass) return;
    UWorld* World = GetWorld();
    if (!World) return;
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    World->SpawnActor<AActor>(BrickClass, Location, FRotator::ZeroRotator, Params);
}
