// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/IgelPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Game/IgelGameInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

AIgelPlayerCharacter::AIgelPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	RollMesh = CreateDefaultSubobject<UStaticMeshComponent>("RollMesh");
	RollMesh->SetupAttachment(RootComponent);
	RollMesh->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	RollMesh->SetVisibility(false);
	RollMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(FName("CameraBoom"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->TargetArmLength = 400.f;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	PlayerCamera = CreateDefaultSubobject<UCameraComponent>(FName("PlayerCamera"));
	PlayerCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	MovementComponent = GetCharacterMovement();
	check(MovementComponent);
	MovementComponent->MaxWalkSpeed = 400.f;
	MovementComponent->bOrientRotationToMovement = true;
	MovementComponent->RotationRate = FRotator(0.f, 700.f, 0.f);
	MovementComponent->AirControl = 0.3f;

	Capsule = GetCapsuleComponent();
	Capsule->SetCapsuleHalfHeight(20.f);
	Capsule->SetCapsuleRadius(20.f);
	
	Capsule->SetSimulatePhysics(false);
	Capsule->SetEnableGravity(false);
}

void AIgelPlayerCharacter::ToggleBallMode()
{
	bIsBallMode = !bIsBallMode;
    
	if (bIsBallMode)
	{
		EnterBallMode();
	}
	else
	{
		ExitBallMode();
	}
}

void AIgelPlayerCharacter::MoveBall(const FVector2D& MovementVector)
{
	if (!bIsBallMode) return;
	
	if (!Capsule || !Capsule->IsSimulatingPhysics())
	{
		return;
	}
    
	AController* MyController = GetController();
	if (!MyController) return;
	
	const FRotator Rotation = MyController->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);
    
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	
	const FVector InputForce = (ForwardDirection * MovementVector.Y + RightDirection * MovementVector.X);
	
	const bool bOnGround = IsOnGround();
	const float ForceMultiplier = bOnGround ? BallMovementForce : BallAirControlForce;
    
	const FVector Force = InputForce * ForceMultiplier;
	
	const FVector CurrentVelocity = Capsule->GetPhysicsLinearVelocity();
	const FVector HorizontalVelocity = FVector(CurrentVelocity.X, CurrentVelocity.Y, 0.f);
	const float CurrentSpeed = HorizontalVelocity.Size();
    
	if (CurrentSpeed < BallMaxSpeed)
	{
		Capsule->AddForce(Force, NAME_None, false);
	}
}

void AIgelPlayerCharacter::JumpBall()
{
	if (!bIsBallMode) return;
	
	if (!Capsule || !Capsule->IsSimulatingPhysics()) return;

	if (IsOnGround())
	{
		const FVector JumpImpulse = FVector(0.f, 0.f, BallJumpImpulse);
		Capsule->AddImpulse(JumpImpulse, NAME_None, false);
	}
}

void AIgelPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	UIgelGameInstance* GameInstance = Cast<UIgelGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		FVector SavedPos = GameInstance->LoadPlayerPosition();
		if (!SavedPos.IsZero())
		{
			SetActorLocation(SavedPos);
		}
	}
}

void AIgelPlayerCharacter::EnterBallMode()
{
	GetMesh()->SetVisibility(false);
	RollMesh->SetVisibility(true);
	
	MovementComponent->SetMovementMode(MOVE_None);
	MovementComponent->StopMovementImmediately();
	MovementComponent->Deactivate();
	
	if (!Capsule) return;

	const FVector Velocity = Capsule->GetPhysicsLinearVelocity();
	
	Capsule->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Capsule->SetCollisionObjectType(ECC_PhysicsBody);
	Capsule->SetCollisionResponseToAllChannels(ECR_Block);
	
	Capsule->SetSimulatePhysics(true);
	Capsule->SetEnableGravity(true);
	Capsule->SetMassOverrideInKg(NAME_None, BallMass, true);
	Capsule->SetLinearDamping(BallLinearDamping);
	Capsule->SetAngularDamping(BallAngularDamping);

	Capsule->SetConstraintMode(EDOFMode::SixDOF);
	Capsule->SetPhysicsLinearVelocity(Velocity);
}

void AIgelPlayerCharacter::ExitBallMode()
{
	const FVector BallVelocity = Capsule->GetPhysicsLinearVelocity();
	const FVector HorizontalVelocity = FVector(BallVelocity.X, BallVelocity.Y, 0.f);

	Capsule->SetSimulatePhysics(false);
	Capsule->SetEnableGravity(false);

	Capsule->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Capsule->SetCollisionObjectType(ECC_Pawn);
	Capsule->SetCollisionResponseToAllChannels(ECR_Block);
	Capsule->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	FRotator NewRotation = FRotator::ZeroRotator;
    
	if (HorizontalVelocity.SizeSquared() > 100.f) 
	{
		NewRotation.Yaw = HorizontalVelocity.Rotation().Yaw;
	}
	else
	{
		if (AController* MyController = GetController())
		{
			NewRotation.Yaw = MyController->GetControlRotation().Yaw;
		}
	}
    
	SetActorRotation(NewRotation);
	
	GetMesh()->SetVisibility(true);
	RollMesh->SetVisibility(false);

	MovementComponent->Activate();
	
	if (BallVelocity.Z > 0.f || !IsOnGround()) 
	{
		MovementComponent->SetMovementMode(MOVE_Falling);
	}
	else
	{
		MovementComponent->SetMovementMode(MOVE_Walking);
	}

	MovementComponent->Velocity = BallVelocity; 
}

bool AIgelPlayerCharacter::IsOnGround() const
{
	if (!bIsBallMode) return false;

	if (!Capsule) return false;
    
	const FVector Start = GetActorLocation();

	const float TraceDistance = Capsule->GetScaledCapsuleHalfHeight() + 20.f;
	const FVector End = Start - FVector(0.f, 0.f, TraceDistance);
    
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	const bool bHit = GetWorld()->SweepSingleByChannel(
		HitResult,
		Start,
		End,
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(Capsule->GetScaledCapsuleRadius() * 0.5f), 
		QueryParams
	);
	return bHit;
}




