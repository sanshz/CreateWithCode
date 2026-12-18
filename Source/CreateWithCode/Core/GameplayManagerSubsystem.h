// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayManagerSubsystem.generated.h"


UENUM(BlueprintType)
enum class EGameMenuState : uint8
{
	Gameplay UMETA(DisplayName = "Gameplay"),
	Inventory UMETA(DisplayName = "Inventory"),
	PauseMenu UMETA(DisplayName = "Pause Menu")
};


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnGameMenuStateChanged,
	EGameMenuState, PreviousState,
	EGameMenuState, NewState
);


UCLASS()
class CREATEWITHCODE_API UGameplayManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()


public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;


	UFUNCTION(BlueprintPure, Category = "Gameplay|Menu")
	EGameMenuState GetMenuState() const;

	UFUNCTION(BlueprintPure, Category = "Gameplay|Menu")
	bool IsMenuOpen() const;

	UFUNCTION(BlueprintCallable, Category = "Gameplay|Menu")
	bool SetMenuState(EGameMenuState NewState);

	UPROPERTY(BlueprintAssignable, Category = "Gameplay|Events")
	FOnGameMenuStateChanged OnMenuStateChanged;


private:
	UPROPERTY(Transient)
	EGameMenuState CurrentMenuState {EGameMenuState::Gameplay};

	
};
