// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataTable.h" 
#include "SpawnData.h"
#include "SpawnManager.generated.h"


UCLASS()
class TOPDOWNITEMLOOTGAME_API ASpawnManager : public AActor
{
	GENERATED_BODY()

private:
    bool bIsSpawningActive = true;
	
public:	
	ASpawnManager();

    void SetSpawningActive(bool bActive);
    void CleanUpSpawnedObjects();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRule")
    FName NextLevelName;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Data")
    TObjectPtr<class UDataTable> SpawnDataTable;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TObjectPtr<class ASpawnVolume> TargetSpawnVolume;

    UFUNCTION()
    void SpawnActor(TSubclassOf<AActor> ClassToSpawn);
};
