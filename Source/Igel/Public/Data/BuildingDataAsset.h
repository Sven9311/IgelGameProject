// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BuildingDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class IGEL_API UBuildingDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	FText BuildingName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	FText BuildingDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
	TObjectPtr<UStaticMesh> BuildingMesh;
	
};
