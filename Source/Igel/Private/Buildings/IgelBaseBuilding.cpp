// Fill out your copyright notice in the Description page of Project Settings.


#include "Buildings/IgelBaseBuilding.h"

#include "Components/PassiveInteractBuildingComponent.h"
#include "Components/PassiveInteractSkipDayComponent.h"
#include "Data/BuildingDataAsset.h"
#include "Game/IgelGameInstance.h"

// Sets default values
AIgelBaseBuilding::AIgelBaseBuilding()
{
	PrimaryActorTick.bCanEverTick = false;

	BuildingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
	SetRootComponent(BuildingMesh);

	BuildingComponent = CreateDefaultSubobject<UPassiveInteractBuildingComponent>(TEXT("PassiveInteractBuilding"));
}

void AIgelBaseBuilding::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (BuildingDataUnfinished && BuildingDataFinished)
	{
		if (bIsBuilt)
		{
			BuildingMesh->SetStaticMesh(BuildingDataFinished->BuildingMesh);
		}
		else
		{
			BuildingMesh->SetStaticMesh(BuildingDataUnfinished->BuildingMesh);
		}
	}
}

void AIgelBaseBuilding::BeginPlay()
{
	Super::BeginPlay();

	GameInstance = Cast<UIgelGameInstance>(GetGameInstance());
	
	if (GameInstance)
	{
		if (GameInstance->bIsInitialState)
		{
			GameInstance->bIsBuildingBuilt = bIsBuilt;
		}
		else
		{
			bIsBuilt = GameInstance->bIsBuildingBuilt;
		}
	}
	
	if (bIsBuilt)
	{
		FinishBuilding();
	}
	else
	{
		if (BuildingComponent)
		{
			BuildingComponent->OnBuildingFinished.AddDynamic(this, &AIgelBaseBuilding::FinishBuilding);
		}
	}
}

void AIgelBaseBuilding::FinishBuilding()
{
	if (BuildingDataFinished && BuildingDataFinished->BuildingMesh)
	{
		BuildingMesh->SetStaticMesh(BuildingDataFinished->BuildingMesh);
	}

	if (BuildingComponent)
	{
		BuildingComponent->DestroyComponent();
		BuildingComponent = nullptr;
	}
	
	bIsBuilt = true;
	if (GameInstance)
	{
		GameInstance->bIsBuildingBuilt = bIsBuilt;
	}
	
	SkipDayComponent = NewObject<UPassiveInteractSkipDayComponent>(this, TEXT("SkipDayComponent"));
	SkipDayComponent->RegisterComponent();
}





