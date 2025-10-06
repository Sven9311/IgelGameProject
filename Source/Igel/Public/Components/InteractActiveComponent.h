// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractActiveComponent.generated.h"


class USphereComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class IGEL_API UInteractActiveComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInteractActiveComponent();

	void TriggerInteract();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<USphereComponent> InteractionRangeSphere;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	float InteractionRadius =  100.f;

	UPROPERTY()
	TArray<AActor*> InteractablesInRange;

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    
	UFUNCTION()
	void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	AActor* GetClosestInteractable() const;
};
