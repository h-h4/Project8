// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnVolume.h"
#include "Components/BoxComponent.h"
#include "NavigationSystem.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ASpawnVolume::ASpawnVolume()
{
    PrimaryActorTick.bCanEverTick = false;

    SpawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBox"));
    RootComponent = SpawnBox;

    SpawnBox->SetBoxExtent(FVector(1000.f, 1000.f, 100.f));

}

FVector ASpawnVolume::GetRandomPointInVolume()
{
    FVector BoxOrigin = SpawnBox->GetComponentLocation();
    FVector BoxExtent = SpawnBox->GetScaledBoxExtent();
    FVector RandomPoint = UKismetMathLibrary::RandomPointInBoundingBox(BoxOrigin, BoxExtent);
    UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    FNavLocation NavLoc;

    if (NavSystem && NavSystem->ProjectPointToNavigation(RandomPoint, NavLoc))
    {
        return NavLoc.Location + FVector(0, 0, 50.f);
    }

    return RandomPoint;
}