// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/InteractActiveComponent.h"

#include "Components/InteractPassiveComponent.h"
#include "Components/SphereComponent.h"
#include "Interfaces/InteractableInterface.h"

UInteractActiveComponent::UInteractActiveComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	InteractionRangeSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionRangeSphere"));
	InteractionRangeSphere->SetSphereRadius(InteractionRadius);
	InteractionRangeSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionRangeSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	InteractionRangeSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void UInteractActiveComponent::TriggerInteract()
{
	
	AActor* ClosestInteractable = GetClosestInteractable();
    
	if (!ClosestInteractable) return;
	
	UInteractPassiveComponent* InteractComp = ClosestInteractable->FindComponentByClass<UInteractPassiveComponent>();
    
	if (InteractComp)
	{
		IInteractableInterface::Execute_OnInteract(InteractComp, GetOwner());
	}
}


void UInteractActiveComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* Owner = GetOwner())
	{
		InteractionRangeSphere->AttachToComponent(Owner->GetRootComponent(), 
			FAttachmentTransformRules::SnapToTargetIncludingScale);
		InteractionRangeSphere->RegisterComponent();
	}

	InteractionRangeSphere->OnComponentBeginOverlap.AddDynamic(this, &UInteractActiveComponent::OnSphereBeginOverlap);
	InteractionRangeSphere->OnComponentEndOverlap.AddDynamic(this, &UInteractActiveComponent::OnSphereEndOverlap);
}

void UInteractActiveComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == GetOwner()) return;

	UInteractPassiveComponent* InteractComp = OtherActor->FindComponentByClass<UInteractPassiveComponent>();

	if (InteractComp)
	{
		InteractablesInRange.AddUnique(OtherActor);
	}
}

void UInteractActiveComponent::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor) return;
    
	InteractablesInRange.Remove(OtherActor);
}

AActor* UInteractActiveComponent::GetClosestInteractable() const
{
	if (InteractablesInRange.IsEmpty()) return nullptr;

	AActor* Owner = GetOwner();
	if (!Owner) return nullptr;

	AActor* Closest = nullptr;
	float ClosestDistSq = FLT_MAX;

	for (AActor* Interactable : InteractablesInRange)
	{
		if (!Interactable) continue;
        
		const float DistSq = FVector::DistSquared(Owner->GetActorLocation(), Interactable->GetActorLocation());
		if (DistSq < ClosestDistSq)
		{
			ClosestDistSq = DistSq;
			Closest = Interactable;
		}
	}
    
	return Closest;
}


