// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/InventoryComponent.h"

#include "Data/ItemDataAsset.h"
#include "Game/IgelGameInstance.h"
#include "Kismet/GameplayStatics.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::AddItem(UItemDataAsset* ItemData, float Amount)
{
	if (ItemData == nullptr) return;

	if (ItemMap.Contains(ItemData))
	{
		ItemMap[ItemData] += Amount;
	}
	else
	{
		ItemMap.Add(ItemData, Amount);
	}

	SaveInventory();
}

void UInventoryComponent::RemoveItem(UItemDataAsset* ItemData, float Amount)
{
	if (ItemData == nullptr) return;

	if (ItemMap.Contains(ItemData))
	{
		if (ItemMap[ItemData] <= Amount)
		{
			ItemMap.Remove(ItemData);
		}
		else
		{
			ItemMap[ItemData] -= Amount;
		}
	}

	SaveInventory();
}

void UInventoryComponent::GetItems()
{
	for (const TPair<UItemDataAsset*, int32>& Item : ItemMap)
	{
		UE_LOG(LogTemp, Display, TEXT("Item %s, %i"), *Item.Key->ItemName.ToString(), Item.Value);
		UE_LOG(LogTemp, Display, TEXT("Current amount of %s is %i"), *UEnum::GetValueAsString(Item.Key->ItemType), GetItemCount(Item.Key->ItemType));
	}
}

void UInventoryComponent::RemoveItemsOfType(EItemType ItemType, int32 Amount)
{
	int32 RemainingToRemove = Amount;

	for (auto It = ItemMap.CreateIterator(); It; ++It)
	{
		if (RemainingToRemove <= 0) break;

		UItemDataAsset* ItemData = It->Key;
		if (ItemData->ItemType != ItemType) continue;

		int32 CurrentAmount = It->Value;
		int32 ToRemove = FMath::Min(CurrentAmount, RemainingToRemove);

		RemoveItem(ItemData, ToRemove);
		RemainingToRemove -= ToRemove;
	}

	SaveInventory();
}

int32 UInventoryComponent::GetItemCount(EItemType ItemType)
{
	int32 ItemCount = 0;

	for (const TPair<UItemDataAsset*, int32>& Item : ItemMap)
	{
		if (Item.Key->ItemType == ItemType)
		{
			ItemCount += Item.Value;
		}
	}
	return ItemCount;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	
	GameInstance = Cast<UIgelGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	if (GameInstance)
	{
		ItemMap = GameInstance->LoadPlayerInventory();
	}
}

void UInventoryComponent::SaveInventory() const
{
	if (GameInstance)
	{
		GameInstance->SavePlayerInventory(ItemMap);
	}
}
