// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "IgelGameInstance.generated.h"

class UItemDataAsset;
/**
 * 
 */
UCLASS()
class IGEL_API UIgelGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UIgelGameInstance();

	UPROPERTY()
	bool bIsInitialState = true;

	// House

	UPROPERTY()
	bool bIsBuildingBuilt = false;
	
	// Inventory
	
	UPROPERTY()
	TMap<UItemDataAsset*, int32> SavedItems;
	
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SavePlayerInventory(const TMap<UItemDataAsset*, int32>& InventoryItems);

	UFUNCTION(BlueprintCallable, Category = "Save System")
	TMap<UItemDataAsset*, int32> LoadPlayerInventory();

	// Player Pos

	UPROPERTY()
	FVector SavedPlayerPosition = FVector::ZeroVector;

	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SavePlayerPosition(const FVector& Position);

	UFUNCTION(BlueprintCallable, Category = "Save System")
	FVector LoadPlayerPosition();

	// Day Handling
	
	UPROPERTY(BlueprintReadWrite, Category = "Game Progress")
	int32 CurrentDay;
	
	UFUNCTION(BlueprintCallable, Category = "Day System")
	void SkipDay();

	// Management
	
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void ClearSavedData();
};
