// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PassiveInteractSkipDayComponent.h"

#include "Buildings/IgelBaseBuilding.h"
#include "Components/InventoryComponent.h"
#include "Game/IgelGameInstance.h"
#include "Kismet/GameplayStatics.h"

void UPassiveInteractSkipDayComponent::OnInteract_Implementation(AActor* Interactor)
{
	Super::OnInteract_Implementation(Interactor);
	
	UIgelGameInstance* GameInstance = Cast<UIgelGameInstance>(UGameplayStatics::GetGameInstance(GetWorld()));

	if (!GameInstance || !Interactor) return;

	// Saving Player Position
	GameInstance->SavePlayerPosition(Interactor->GetActorLocation());
	
	// Skip day and reload Level
	GameInstance->SkipDay();
}
