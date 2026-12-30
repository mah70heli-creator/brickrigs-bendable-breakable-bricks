#include "SpawnMenuInputComponent.h"
#include "SpawnMenuWidget.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/InputComponent.h"

USpawnMenuInputComponent::USpawnMenuInputComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USpawnMenuInputComponent::BeginPlay()
{
    Super::BeginPlay();

    APawn* Pawn = Cast<APawn>(GetOwner());
    APlayerController* PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
    if (!PC) return;

    if (SpawnMenuClass)
    {
        MenuInstance = CreateWidget<USpawnMenuWidget>(PC, SpawnMenuClass);
        if (MenuInstance)
        {
            MenuInstance->AddToViewport(100);
        }
    }

    if (UInputComponent* IC = PC->InputComponent)
    {
        IC->BindKey(EKeys::F6, IE_Pressed, this, &USpawnMenuInputComponent::OnTogglePressed);
    }
}

void USpawnMenuInputComponent::OnTogglePressed()
{
    if (MenuInstance)
    {
        MenuInstance->Toggle();
    }
}
