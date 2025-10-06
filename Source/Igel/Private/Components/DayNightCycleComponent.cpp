// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DayNightCycleComponent.h"

#include "Engine/DirectionalLight.h"
#include "Kismet/GameplayStatics.h"

UDayNightCycleComponent::UDayNightCycleComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	CurrentHour = 6.f;
	TimeSpeed = 60.f;
	DayStartHour = 6.f;
	DayEndHour = 24.f;
	bTimeFrozen = false;
}


void UDayNightCycleComponent::StartDay()
{
	CurrentHour = DayStartHour;
	bTimeFrozen = false;
}

void UDayNightCycleComponent::FreezeTime()
{
	bTimeFrozen = true;
}

bool UDayNightCycleComponent::IsDayOver() const
{
	return CurrentHour >= DayEndHour;
}

void UDayNightCycleComponent::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADirectionalLight::StaticClass(), FoundActors);
	if (FoundActors.Num() > 0)
	{
		Sun = Cast<ADirectionalLight>(FoundActors[0]);
	}
	
	StartDay();
}


void UDayNightCycleComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bTimeFrozen) return;

	CurrentHour += (DeltaTime / 3600.f) * TimeSpeed;

	if (Sun)
	{
		float NormalizedTime = (CurrentHour - DayStartHour) / (DayEndHour - DayStartHour); // 0.0 - 1.0
		float SunAngle = FMath::Lerp(3.0f, 177.0f, NormalizedTime);

		Sun->SetActorRotation(FRotator(-SunAngle, 0, 0));
	}
	
	if (CurrentHour >= DayEndHour)
	{
		CurrentHour = DayEndHour;
		FreezeTime();
	}

	GEngine->AddOnScreenDebugMessage(1, 1.f, FColor::Black, FString::Printf(TEXT("CurrentTime: %f"), CurrentHour));
}

