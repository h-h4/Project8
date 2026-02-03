// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SpawnManager.h"
#include "TopDownItemLootGameGameMode.generated.h"

UCLASS(minimalapi)
class ATopDownItemLootGameGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATopDownItemLootGameGameMode();

    float RoundTimer = 0.0f;

    virtual void Tick(float DeltaTime) override;
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRule")
    int32 CurrentRound = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameRule")
    int32 MaxRounds = 3;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameRule")
    EGameState CurrentState;


    void StartRound();
    void EndRound(); 
    void LevelClear();  

protected:
   
    UPROPERTY()
    class ASpawnManager* SpawnManager;

    UPROPERTY(EditAnywhere, Category = "GameRule")
    float RoundDuration = 60.0f;

private:
    void OpenNextLevel();
};


