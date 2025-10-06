// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/InteractableItemBase.h"

#include "Data/ItemDataAsset.h"

AInteractableItemBase::AInteractableItemBase()
{
	PrimaryActorTick.bCanEverTick = false;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	SetRootComponent(ItemMesh);
}

void AInteractableItemBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (ItemData && ItemData->ItemMesh)
	{
		ItemMesh->SetStaticMesh(ItemData->ItemMesh);
	}
}


