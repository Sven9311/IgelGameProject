// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/IgelGameInstance.h"

#include "Kismet/GameplayStatics.h"

UIgelGameInstance::UIgelGameInstance()
{
	CurrentDay = 1;
}

void UIgelGameInstance::SavePlayerInventory(const TMap<UItemDataAsset*, int32>& InventoryItems)
{
	SavedItems = InventoryItems;
}

TMap<UItemDataAsset*, int32> UIgelGameInstance::LoadPlayerInventory()
{
	return SavedItems;
}

void UIgelGameInstance::SavePlayerPosition(const FVector& Position)
{
	SavedPlayerPosition = Position;
}

FVector UIgelGameInstance::LoadPlayerPosition()
{
	return SavedPlayerPosition;
}

void UIgelGameInstance::SkipDay()
{
	CurrentDay++;
	bIsInitialState = false;

	UWorld* World = GetWorld();
	if (World)
	{
		FName CurrentLevelName = FName(*UGameplayStatics::GetCurrentLevelName(World));
		UGameplayStatics::OpenLevel(World, CurrentLevelName);
	}
}

void UIgelGameInstance::ClearSavedData()
{
}
