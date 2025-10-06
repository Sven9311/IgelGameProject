// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/InteractPassiveComponent.h"
#include "PassiveInteractBuildingComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBuildingFinishedSignature);

/**
 * 
 */
UCLASS()
class IGEL_API UPassiveInteractBuildingComponent : public UInteractPassiveComponent
{
	GENERATED_BODY()

public:

	// VARIABLES
	
	UPROPERTY(BlueprintReadOnly, Category = "Building")
	bool bIsBuilt = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	int32 MaxRessources;

	UPROPERTY()
	FOnBuildingFinishedSignature OnBuildingFinished;

	// FUNCTIONS
	
	UFUNCTION(BlueprintCallable, Category = "Building")
	float GetCurrentPercentage();

	UFUNCTION(BlueprintCallable, Category = "Building")
	void AddRessources(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Building")
	int32 GetCurrentRessources();

	UFUNCTION(BlueprintCallable, Category = "Building")
	int32 GetMaxRessources();

	UFUNCTION(BlueprintCallable, Category = "Building")
	int32 GetRessourcesMissingCount();

protected:

	virtual void OnInteract_Implementation(AActor* Interactor) override;

private:
	// VARIABLES
	int32 CurrentRessources = 0;

	//FUNCTIONS
	void FinishBuilding();
	
};
