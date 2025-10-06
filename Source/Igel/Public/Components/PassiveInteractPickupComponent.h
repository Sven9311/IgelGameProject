// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/InteractPassiveComponent.h"
#include "PassiveInteractPickupComponent.generated.h"

class UItemDataAsset;
/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class IGEL_API UPassiveInteractPickupComponent : public UInteractPassiveComponent
{
	GENERATED_BODY()

public:
	UPassiveInteractPickupComponent();

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UItemDataAsset> ItemData;

	UPROPERTY(BlueprintReadOnly)
	int32 Amount = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Pickup Animation")
	float PickupAnimationDuration = 0.25f;

	UPROPERTY(EditDefaultsOnly, Category = "PickupAnimation")
	TObjectPtr<class UCurveFloat> PickupScaleCurve;

protected:
	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	bool bIsAnimatingPickup = false;
	float AnimationTimeElapsed = 0.0f;
	FVector OriginalScale = FVector::OneVector;
};
