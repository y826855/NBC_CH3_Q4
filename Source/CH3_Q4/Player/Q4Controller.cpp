// Fill out your copyright notice in the Description page of Project Settings.


#include "Q4Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PlayerPawn.h"


void AQ4Controller::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
}

void AQ4Controller::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AQ4Controller::HandleMove);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AQ4Controller::HandleMoveCompleted);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Canceled, this, &AQ4Controller::HandleMoveCompleted);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AQ4Controller::HandleLook);
	}
}

void AQ4Controller::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PossessedPawn = Cast<APlayerPawn>(GetPawn());
}

void AQ4Controller::OnUnPossess()
{
	PossessedPawn = nullptr;
	Super::OnUnPossess();
}

void AQ4Controller::HandleMove(const FInputActionValue& Value)
{
	if (!PossessedPawn) return;
	FVector2D MovementVector = Value.Get<FVector2D>();
	PossessedPawn->SetDirection(MovementVector);
}

void AQ4Controller::HandleMoveCompleted(const FInputActionValue&)
{
	if (!PossessedPawn) return;
	PossessedPawn->SetDirection(FVector2D::ZeroVector);
}

void AQ4Controller::HandleLook(const FInputActionValue& Value)
{
	if (!PossessedPawn) return;
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	PossessedPawn->Look(LookAxisVector);
}
