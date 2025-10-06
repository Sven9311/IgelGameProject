// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableItemBase.generated.h"

class UItemDataAsset;
class USphereComponent;

UCLASS()
class IGEL_API AInteractableItemBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AInteractableItemBase();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	TObjectPtr<UItemDataAsset> ItemData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	int32 Amount = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> ItemMesh;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
};
