#include "PlayerPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"

APlayerPawn::APlayerPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	SetRootComponent(CapsuleComponent);
	CapsuleComponent->InitCapsuleSize(42.0f, 96.0f);

	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->SetupAttachment(CapsuleComponent);
	SkeletalMeshComponent->SetRelativeLocation(FVector(0.0f, 0.0f, -96.0f));

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(CapsuleComponent);
	SpringArmComponent->bDoCollisionTest = false;
	CurrentPitch = SpringArmComponent->GetRelativeRotation().Pitch;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent);
}

void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();

	const float HalfHeight = CapsuleComponent ? CapsuleComponent->GetScaledCapsuleHalfHeight() : 0.0f;
	SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, HalfHeight));
}

void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!Direction.IsNearlyZero())
	{
		const FVector ForwardMovement = GetActorForwardVector() * Direction.Y;
		const FVector RightMovement = GetActorRightVector() * Direction.X;
		const FVector Movement = (ForwardMovement + RightMovement).GetClampedToMaxSize(1.0f) * MoveSpeed * DeltaTime;
		AddActorWorldOffset(Movement, true);
	}
}

void APlayerPawn::SetDirection(FVector2D Vector2)
{
	Direction = Vector2.GetClampedToMaxSize(1.0f);
}

void APlayerPawn::Look(FVector2D Vector2)
{
	UWorld* World = GetWorld();
	const float DeltaSeconds = World ? World->GetDeltaSeconds() : 0.0f;
	
	const float DeltaYaw = Vector2.X * LookSpeed * DeltaSeconds;
	const float DeltaPitch = Vector2.Y * LookSpeed * DeltaSeconds;

	// Yaw
	AddActorLocalRotation(FRotator(0.0f, DeltaYaw, 0.0f));

	// Pitch

	CurrentPitch = FMath::Clamp(CurrentPitch + DeltaPitch, MinPitch, MaxPitch);

	if (SpringArmComponent)
	{
		SpringArmComponent->SetRelativeRotation(
			FRotator(CurrentPitch, 0.0f, 0.0f));
	}
}