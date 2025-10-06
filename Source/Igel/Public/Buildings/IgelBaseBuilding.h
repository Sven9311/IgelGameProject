// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IgelBaseBuilding.generated.h"

class UIgelGameInstance;
class UPassiveInteractSkipDayComponent;
class UPassiveInteractBuildingComponent;
class UBuildingDataAsset;

UCLASS()
class IGEL_API AIgelBaseBuilding : public AActor
{
	GENERATED_BODY()
	
public:	
	AIgelBaseBuilding();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	TObjectPtr<UBuildingDataAsset> BuildingDataUnfinished;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	TObjectPtr<UBuildingDataAsset> BuildingDataFinished;

	UPROPERTY(BlueprintReadOnly, Category = "Building")
	TObjectPtr<UStaticMeshComponent> BuildingMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	TObjectPtr<UPassiveInteractBuildingComponent> BuildingComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	TObjectPtr<UPassiveInteractSkipDayComponent> SkipDayComponent;

	UPROPERTY(EditAnywhere, Category = "Building")
	bool bIsBuilt = false;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	UFUNCTION()
	void FinishBuilding();

private:

	UPROPERTY()
	TObjectPtr<UIgelGameInstance> GameInstance = nullptr;
	
};
