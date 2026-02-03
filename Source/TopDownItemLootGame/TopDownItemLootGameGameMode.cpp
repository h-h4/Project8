#include "TopDownItemLootGameGameMode.h"
#include "TopDownItemLootGamePlayerController.h"
#include "TopDownItemLootGameCharacter.h"
#include "SpawnManager.h"
#include "Kismet/GameplayStatics.h"

ATopDownItemLootGameGameMode::ATopDownItemLootGameGameMode()
{

    PlayerControllerClass = ATopDownItemLootGamePlayerController::StaticClass();
    DefaultPawnClass = ATopDownItemLootGameCharacter::StaticClass();

    PrimaryActorTick.bCanEverTick = true;
    CurrentState = EGameState::WaitingToStart;
}

void ATopDownItemLootGameGameMode::BeginPlay()
{
    Super::BeginPlay();

    AActor* FoundActor = UGameplayStatics::GetActorOfClass(GetWorld(), ASpawnManager::StaticClass());
    SpawnManager = Cast<ASpawnManager>(FoundActor);

    if (!SpawnManager)
    {
        UE_LOG(LogTemp, Warning, TEXT("GameMode: SpawnManager Not Found!"));
    }

    StartRound();
}

void ATopDownItemLootGameGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (CurrentState == EGameState::InProgress)
    {
        RoundTimer -= DeltaTime;

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Yellow, FString::Printf(TEXT("Time Left: %.1f"), RoundTimer));
        }

        if (RoundTimer <= 0.0f)
        {
            EndRound();
        }
    }
}

void ATopDownItemLootGameGameMode::StartRound()
{
    CurrentState = EGameState::InProgress;
    RoundTimer = RoundDuration;

    UE_LOG(LogTemp, Warning, TEXT(">>> Round %d START! <<<"), CurrentRound);

    if (SpawnManager)
    {
        // 다시 스폰 시작
        SpawnManager->SetSpawningActive(true);
    }
}

void ATopDownItemLootGameGameMode::EndRound()
{
    CurrentState = EGameState::RoundClear;
    UE_LOG(LogTemp, Warning, TEXT(">>> Round %d CLEARED! <<<"), CurrentRound);

    if (SpawnManager)
    {
        SpawnManager->SetSpawningActive(false);
        SpawnManager->CleanUpSpawnedObjects();
    }
    if (CurrentRound < MaxRounds)
    {
        CurrentRound++;
        FTimerHandle WaitHandle;
        GetWorld()->GetTimerManager().SetTimer(WaitHandle, this, &ATopDownItemLootGameGameMode::StartRound, 3.0f, false);
    }
    else
    {
        LevelClear();
    }
}

void ATopDownItemLootGameGameMode::LevelClear()
{
    CurrentState = EGameState::LevelClear;

    UE_LOG(LogTemp, Warning, TEXT("!!! ALL ROUNDS CLEAR! Moving to next level in 3.0 seconds... !!!"));

    FTimerHandle LevelTimerHandle;
    GetWorld()->GetTimerManager().SetTimer(LevelTimerHandle, this, &ATopDownItemLootGameGameMode::OpenNextLevel, 3.0f, false);
}

void ATopDownItemLootGameGameMode::OpenNextLevel()
{
    if (SpawnManager && !SpawnManager->NextLevelName.IsNone())
    {
        UGameplayStatics::OpenLevel(GetWorld(), SpawnManager->NextLevelName);
    }
    else
    {
        FString CurrentLevelName = GetWorld()->GetMapName();
        CurrentLevelName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);
        UGameplayStatics::OpenLevel(GetWorld(), FName(*CurrentLevelName));

        UE_LOG(LogTemp, Warning, TEXT("No Next Level defined in SpawnManager. Restarting..."));
    }
}