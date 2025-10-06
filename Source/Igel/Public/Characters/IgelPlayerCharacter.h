// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IgelPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class IGEL_API AIgelPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIgelPlayerCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	TObjectPtr<UCameraComponent> PlayerCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Meshes")
	TObjectPtr<UStaticMeshComponent> RollMesh;

	void ToggleBallMode();
	void MoveBall(const FVector2D& MovementVector);
	void JumpBall();

	FORCEINLINE bool IsBallMode() const { return bIsBallMode; }

protected:
	virtual void BeginPlay() override;
	
private:

	bool bIsBallMode = false;
	
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallMovementForce = 50000.f;
    
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallJumpImpulse = 18000.f;
    
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallAirControlForce = 20000.f;
    
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallMaxSpeed = 800.f;
    
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallMass = 50.f;
    
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallLinearDamping = 0.3f;
    
	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float BallAngularDamping = 0.6f;

	UPROPERTY(EditDefaultsOnly, Category = "Ball Mode")
	float GroundCheckSphereScale = 0.5f;

	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> MovementComponent;

	UPROPERTY()
	TObjectPtr<UCapsuleComponent> Capsule;

	void EnterBallMode();
	void ExitBallMode();
	auto IsOnGround() const -> bool;
};
