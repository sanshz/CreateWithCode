// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CreateWithCode/Core/GameplayManagerSubsystem.h"
#include "CustomPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UEnhancedInputLocalPlayerSubsystem;

UCLASS()
class CREATEWITHCODE_API ACustomPlayerController : public APlayerController
{
	GENERATED_BODY()


public:
	ACustomPlayerController();


protected:
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Mapping Contexts")
	TObjectPtr<UInputMappingContext> GameplayMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Mapping Contexts")
	TObjectPtr<UInputMappingContext> MenuMappingContext;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> ToggleInventoryAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> TogglePauseMenuAction;


	UFUNCTION(BlueprintImplementableEvent, Category = "Gameplay|UI")
	void BP_ApplyMenuState(EGameMenuState NewState);


private:
	UEnhancedInputLocalPlayerSubsystem* GetInputSubsystem() const;

	UGameplayManagerSubsystem* GetGameplayManager() const;

	void InitializeInputMappings();

	void ToggleInventory();
	void TogglePauseMenu();

	UFUNCTION()
	void HandleMenuStateChanged(EGameMenuState PreviousState, EGameMenuState NewState);

	void ApplyMenuState(EGameMenuState NewState);


};
