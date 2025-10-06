// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/InteractPassiveComponent.h"
#include "PassiveInteractSkipDayComponent.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class IGEL_API UPassiveInteractSkipDayComponent : public UInteractPassiveComponent
{
	GENERATED_BODY()
	
protected:
	virtual void OnInteract_Implementation(AActor* Interactor) override;
	
};
