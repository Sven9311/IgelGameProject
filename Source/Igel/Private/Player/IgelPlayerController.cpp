// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/IgelPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Characters/IgelPlayerCharacter.h"
#include "Components/InteractActiveComponent.h"

void AIgelPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (InputMappingContext)
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
	PlayerCharacter = Cast<AIgelPlayerCharacter>(GetPawn());
}

void AIgelPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AIgelPlayerController::HandleMove);
		}

		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AIgelPlayerController::HandleLook);
		}

		if (JumpAction)
		{
			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &AIgelPlayerController::HandleJump);
			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &AIgelPlayerController::HandleStopJump);
		}
		
		if (ToggleBallAction)
		{
			EnhancedInput->BindAction(ToggleBallAction, ETriggerEvent::Started, this, &AIgelPlayerController::HandleToggleBall);
		}

		if (InteractAction)
		{
			EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &AIgelPlayerController::HandleInteract);
		}
	}
}

void AIgelPlayerController::HandleMove(const FInputActionValue& value)
{
	if (!PlayerCharacter) return;

	const FVector2D MovementVector = value.Get<FVector2D>();

	if (PlayerCharacter->IsBallMode())
	{
		PlayerCharacter->MoveBall(MovementVector);
	}
	else
	{
		const FRotator Rotation = GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw,0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		PlayerCharacter->AddMovementInput(ForwardDirection, MovementVector.Y);
		PlayerCharacter->AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AIgelPlayerController::HandleLook(const FInputActionValue& value)
{
	const FVector2D LookAxisVector = value.Get<FVector2D>();
	
	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void AIgelPlayerController::HandleJump()
{
	if (!PlayerCharacter) return;
    
	if (PlayerCharacter->IsBallMode())
	{
		PlayerCharacter->JumpBall();
	}
	else
	{
		PlayerCharacter->Jump();
	}
}

void AIgelPlayerController::HandleStopJump()
{
	if (!PlayerCharacter) return;
    
	if (!PlayerCharacter->IsBallMode())
	{
		PlayerCharacter->StopJumping();
	}
}

void AIgelPlayerController::HandleToggleBall()
{
	if (PlayerCharacter)
	{
		PlayerCharacter->ToggleBallMode();
	}
}

void AIgelPlayerController::HandleInteract()
{
	if (!PlayerCharacter) return;

	if (UInteractActiveComponent* InteractComponent = PlayerCharacter->FindComponentByClass<UInteractActiveComponent>())
	{
		InteractComponent->TriggerInteract();
	}
}
