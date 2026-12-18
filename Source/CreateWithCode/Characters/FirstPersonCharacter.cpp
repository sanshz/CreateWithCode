// Fill out your copyright notice in the Description page of Project Settings.


#include "FirstPersonCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"

#include "CreateWithCode/Inventory/InventoryComponent.h"


AFirstPersonCharacter::AFirstPersonCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 88.0f);

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->JumpZVelocity = 420.0f;
	GetCharacterMovement()->AirControl = 0.3f;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));

	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());

	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));

	FirstPersonCamera->bUsePawnControlRotation = true;

	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));

}


void AFirstPersonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput {Cast<UEnhancedInputComponent>(PlayerInputComponent)};

	if (!EnhancedInput)
	{ 
		// UE_LOG(LogTemp, Warning, TEXT("FirstPersonCharacter: EnhancedInputComponent unavailable."));
		return;
	}

	if (MoveAction)
	{ EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFirstPersonCharacter::Move); }
	else
	{ /* UE_LOG(LogTemp, Warning, TEXT("FirstPersonCharacter: MoveAction is not assigned")); */ }

	if (LookAction)
	{ EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFirstPersonCharacter::Look); }
	else
	{ /* UE_LOG(LogTemp, Warning, TEXT("FirstPersonCharacter: Lookaction is not assigned.")); */ }

	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);

		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Canceled, this, &ACharacter::StopJumping);
	}
	else
	{ /* UE_LOG(LogTemp, Warning, TEXT("FirstPersonCharacter: JumpAction is not assigned.")); */ }

}


void AFirstPersonCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementInput {Value.Get<FVector2D>()};

	if (!Controller)
	{ return; }

	const FRotator ControlRotation {Controller->GetControlRotation()};

	const FRotator YawRotation(0.0f, ControlRotation.Yaw, 0.0f);

	const FVector ForwardDirection {FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X)};

	const FVector RightDirection {FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y)};

	AddMovementInput(ForwardDirection, MovementInput.Y);
	AddMovementInput(RightDirection, MovementInput.X);

}


void AFirstPersonCharacter::Look(const FInputActionValue &Value)
{
	const FVector2D LookInput {Value.Get<FVector2D>()};

	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);

}

