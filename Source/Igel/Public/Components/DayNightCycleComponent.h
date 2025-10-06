// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DayNightCycleComponent.generated.h"


class ADirectionalLight;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class IGEL_API UDayNightCycleComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UDayNightCycleComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time")
	float CurrentHour;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time")
	float TimeSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time")
	float DayStartHour;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Time")
	float DayEndHour;

	UPROPERTY(BlueprintReadOnly, Category="Time")
	bool bTimeFrozen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time")
	TObjectPtr<ADirectionalLight> Sun;

	UFUNCTION(BlueprintCallable, Category="Time")
	void StartDay();

	UFUNCTION(BlueprintCallable, Category="Time")
	void FreezeTime();

	UFUNCTION(BlueprintPure, Category="Time")
	bool IsDayOver() const;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	

		
};
