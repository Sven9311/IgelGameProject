// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interfaces/InteractableInterface.h"

#include "InteractPassiveComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class IGEL_API UInteractPassiveComponent : public UActorComponent, public IInteractableInterface
{
	GENERATED_BODY()

public:	
	UInteractPassiveComponent();

protected:
	virtual void OnInteract_Implementation(AActor* Interactor) override;
};
