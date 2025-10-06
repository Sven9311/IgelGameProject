// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PassiveInteractPickupComponent.h"

#include "Components/InventoryComponent.h"
#include "Items/InteractableItemBase.h"

UPassiveInteractPickupComponent::UPassiveInteractPickupComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UPassiveInteractPickupComponent::OnInteract_Implementation(AActor* Interactor)
{
	Super::OnInteract_Implementation(Interactor);
	
	AActor* Owner = GetOwner();
	if (!Owner) return;

	SetActive(false);
	Owner->SetActorEnableCollision(false);

	if (UInventoryComponent* Inventory = Interactor->FindComponentByClass<UInventoryComponent>())
	{
		Inventory->AddItem(ItemData, Amount);
		Inventory->GetItems();
	}
	
	OriginalScale = Owner->GetActorScale3D();
	AnimationTimeElapsed = 0.0f;
	bIsAnimatingPickup = true;
	SetComponentTickEnabled(true);
}

void UPassiveInteractPickupComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (const AInteractableItemBase* ItemActor = Cast<AInteractableItemBase>(GetOwner()))
	{
		ItemData = ItemActor->ItemData;
		Amount = ItemActor->Amount;
	}
}

void UPassiveInteractPickupComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bIsAnimatingPickup) return;

	AnimationTimeElapsed += DeltaTime;
	float Alpha = AnimationTimeElapsed / PickupAnimationDuration;

	if (Alpha >= 1.0f)
	{
		GetOwner()->Destroy();
		return;
	}

	if (PickupScaleCurve)
	{
		const float ScaleFactor = PickupScaleCurve->GetFloatValue(Alpha);
		GetOwner()->SetActorScale3D(OriginalScale * ScaleFactor);
	}
}
