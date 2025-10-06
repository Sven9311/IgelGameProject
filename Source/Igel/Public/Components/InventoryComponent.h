// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"


class UIgelGameInstance;
enum class EItemType : uint8;
class UItemDataAsset;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class IGEL_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();

	UFUNCTION()
	void AddItem(UItemDataAsset* ItemData, float Amount);

	UFUNCTION()
	void RemoveItem(UItemDataAsset* ItemData, float Amount);

	UFUNCTION()
	void GetItems();

	UFUNCTION()
	void RemoveItemsOfType(EItemType ItemType, int32 Amount);
	
	int32 GetItemCount(EItemType ItemType);
	TMap<UItemDataAsset*, int32> GetItemMap() const { return ItemMap; }

protected:
	virtual void BeginPlay() override;

private:
	
	UPROPERTY()
	TMap<UItemDataAsset*, int32> ItemMap;

	UPROPERTY()
	TObjectPtr<UIgelGameInstance> GameInstance = nullptr;

	void SaveInventory() const;
};
