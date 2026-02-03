#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SpawnData.generated.h" // 파일명에 맞게 변경!


UENUM(BlueprintType)
enum class EGameState : uint8
{
    WaitingToStart  UMETA(DisplayName = "Waiting To Start"),
    InProgress      UMETA(DisplayName = "In Progress"),
    RoundClear      UMETA(DisplayName = "Round Clear"),
    GameOver        UMETA(DisplayName = "Game Over"),
    LevelClear      UMETA(DisplayName = "Level Clear")
};


USTRUCT(BlueprintType)
struct FSpawnData : public FTableRowBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AActor> ActorClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float SpawnInterval = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 InitialSpawnCount = 0;
};