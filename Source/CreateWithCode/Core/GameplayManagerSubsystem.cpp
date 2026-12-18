// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayManagerSubsystem.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"


void UGameplayManagerSubsystem::Initialize(FSubsystemCollectionBase &Collection)
{
    Super::Initialize(Collection);


    CurrentMenuState = EGameMenuState::Gameplay;

}


void UGameplayManagerSubsystem::Deinitialize()
{
    CurrentMenuState = EGameMenuState::Gameplay;

    Super::Deinitialize();


}


EGameMenuState UGameplayManagerSubsystem::GetMenuState() const
{ return CurrentMenuState; }


bool UGameplayManagerSubsystem::IsMenuOpen() const
{ return CurrentMenuState != EGameMenuState::Gameplay; }


bool UGameplayManagerSubsystem::SetMenuState(EGameMenuState NewState)
{
    UGameInstance* GameInstance {GetGameInstance()};

    if (!GameInstance || !GameInstance->GetWorld())
    { return false; }

    const bool bShouldPause {NewState != EGameMenuState::Gameplay};

    const bool bCurrentlyPaused {UGameplayStatics::IsGamePaused(GameInstance)};

    if (bCurrentlyPaused != bShouldPause)
    {
        const bool bPauseSucceeded {UGameplayStatics::SetGamePaused(GameInstance, bShouldPause)};

        if (!bPauseSucceeded)
        { 
            // UE_LOG(LogTemp, Warning, TEXT("GameplayManager: Failed to change pause state."));
            return false;
        }
    }

    if (CurrentMenuState == NewState)
    { return true; }

    const EGameMenuState PreviousState {CurrentMenuState};

    CurrentMenuState = NewState;

    OnMenuStateChanged.Broadcast(PreviousState, CurrentMenuState);

    return true;

}
