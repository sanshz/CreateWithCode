// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"

#include "Engine/LocalPlayer.h"
#include "Engine/GameInstance.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"


ACustomPlayerController::ACustomPlayerController()
{ bShowMouseCursor = false; }


void ACustomPlayerController::BeginPlay()
{
    Super::BeginPlay();


    if (!IsLocalController())
    { return; }

    UGameplayManagerSubsystem* Manager {GetGameplayManager()};

    if (Manager)
    { Manager->OnMenuStateChanged.AddUniqueDynamic(this, &ACustomPlayerController::HandleMenuStateChanged); }

    InitializeInputMappings();

    ApplyMenuState(Manager ? Manager->GetMenuState() : EGameMenuState::Gameplay);

}


void ACustomPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();


    UEnhancedInputComponent* EnhancedInput {Cast<UEnhancedInputComponent>(InputComponent)};

    if (!EnhancedInput)
    { 
        // UE_LOG(LogTemp, Warning, TEXT("CustomPlayerController: EnhancedInputComponent unavailable"));
        return;
    }

    if (ToggleInventoryAction)
    { EnhancedInput->BindAction(ToggleInventoryAction, ETriggerEvent::Started, this, &ACustomPlayerController::ToggleInventory); }
    else
    { /* UE_LOG(LogTemp, Warning, TEXT("CustomPlayerController: ToggleInventoryAction is not assigned.")); */ }

    if (TogglePauseMenuAction)
    { EnhancedInput->BindAction(TogglePauseMenuAction, ETriggerEvent::Started, this, &ACustomPlayerController::TogglePauseMenu); }
    else
    { /* UE_LOG(LogTemp, Warning, TEXT("CustomPlayerController: TogglePauseMenuAction is not assigned.")); */ }

}


void ACustomPlayerController::EndPlay(EEndPlayReason::Type EndPlayReason)
{
    if (UGameplayManagerSubsystem* Manager {GetGameplayManager()})
    { Manager->OnMenuStateChanged.RemoveDynamic(this, &ACustomPlayerController::HandleMenuStateChanged); }

    if (UEnhancedInputLocalPlayerSubsystem* Subsystem {GetInputSubsystem()})
    {
        if (GameplayMappingContext)
        { Subsystem->RemoveMappingContext(GameplayMappingContext); }

        if (MenuMappingContext)
        { Subsystem->RemoveMappingContext(MenuMappingContext); }
    }

    Super::EndPlay(EndPlayReason);


}


UEnhancedInputLocalPlayerSubsystem* ACustomPlayerController::GetInputSubsystem() const
{
    ULocalPlayer* LocalPlayer {GetLocalPlayer()};

    if (!LocalPlayer)
    { return nullptr; }

    return ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

}

UGameplayManagerSubsystem* ACustomPlayerController::GetGameplayManager() const
{
    UGameInstance* GameInstance {GetGameInstance()};

    return GameInstance ? GameInstance->GetSubsystem<UGameplayManagerSubsystem>() : nullptr;
}


void ACustomPlayerController::InitializeInputMappings()
{
    UEnhancedInputLocalPlayerSubsystem* Subsystem {GetInputSubsystem()};

    if (!Subsystem)
    {
        // UE_LOG(LogTemp, Warning, TEXT("CustomPlayerController: Enhanced Input subsystem unavailable."));
        return;
    }

    if (MenuMappingContext)
    { Subsystem->AddMappingContext(MenuMappingContext, 10); }
    else
    { /* UE_LOG(LogTemp, Warning, TEXT("CustomPlayerController: MenuMappingContext is not assigned.")); */ }

    if (!GameplayMappingContext)
    { UE_LOG(LogTemp, Warning, TEXT("CustomPlayerController: GameplayMappingContext is not assigned.")); }

}


void ACustomPlayerController::ToggleInventory()
{
    UGameplayManagerSubsystem* Manager {GetGameplayManager()};

    if (!Manager)
    { return; }

    const EGameMenuState NewState {
        (Manager->GetMenuState() == EGameMenuState::Inventory) ? EGameMenuState::Gameplay : EGameMenuState::Inventory
    };

    Manager->SetMenuState(NewState);

}


void ACustomPlayerController::TogglePauseMenu()
{
    UGameplayManagerSubsystem* Manager {GetGameplayManager()};

    if (!Manager)
    { return; }

    const EGameMenuState NewState {
        (Manager->GetMenuState() == EGameMenuState::PauseMenu) ? EGameMenuState::Gameplay : EGameMenuState::PauseMenu
    };

    Manager->SetMenuState(NewState);

}


void ACustomPlayerController::HandleMenuStateChanged(EGameMenuState PreviousState, EGameMenuState NewState)
{ ApplyMenuState(NewState); }


void ACustomPlayerController::ApplyMenuState(EGameMenuState NewState)
{
    const bool bGameplay {NewState == EGameMenuState::Gameplay};

    if (UEnhancedInputLocalPlayerSubsystem* Subsystem {GetInputSubsystem()})
    {
        if (GameplayMappingContext)
        {
            if (bGameplay)
            { Subsystem->AddMappingContext(GameplayMappingContext, 0); }
            else
            { Subsystem->RemoveMappingContext(GameplayMappingContext); }
        }
    }

    if (bGameplay)
    {
        FInputModeGameOnly InputMode;
        SetInputMode(InputMode);

        bShowMouseCursor = false;
    }
    else
    {
        FInputModeGameAndUI InputMode;

        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

        InputMode.SetHideCursorDuringCapture(false);

        SetInputMode(InputMode);
        bShowMouseCursor = true;
    }

    BP_ApplyMenuState(NewState);

}
