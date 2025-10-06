// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PassiveInteractBuildingComponent.h"

#include "Components/InventoryComponent.h"
#include "Data/ItemDataAsset.h"

void UPassiveInteractBuildingComponent::OnInteract_Implementation(AActor* Interactor)
{
	Super::OnInteract_Implementation(Interactor);

	if (bIsBuilt) return;

	UInventoryComponent* InventoryComponent = Interactor->GetComponentByClass<UInventoryComponent>();
	if (InventoryComponent)
	{
		int32 RessourceCount = InventoryComponent->GetItemCount(EItemType::Resource);
		
		int32 ToAdd = FMath::Min(RessourceCount, GetRessourcesMissingCount());
		
		InventoryComponent->RemoveItemsOfType(EItemType::Resource, ToAdd);
		AddRessources(ToAdd);
	}
}

float UPassiveInteractBuildingComponent::GetCurrentPercentage()
{
	return static_cast<float>(CurrentRessources) / static_cast<float>(MaxRessources);
}

void UPassiveInteractBuildingComponent::AddRessources(int32 Amount)
{
	CurrentRessources += Amount;

	if (CurrentRessources >= MaxRessources)
	{
		FinishBuilding();
	}
}

int32 UPassiveInteractBuildingComponent::GetCurrentRessources()
{
	return CurrentRessources;
}

int32 UPassiveInteractBuildingComponent::GetMaxRessources()
{
	return MaxRessources;
}

int32 UPassiveInteractBuildingComponent::GetRessourcesMissingCount()
{
	return (MaxRessources-CurrentRessources);
}


void UPassiveInteractBuildingComponent::FinishBuilding()
{
	bIsBuilt = true;
	OnBuildingFinished.Broadcast();
}
