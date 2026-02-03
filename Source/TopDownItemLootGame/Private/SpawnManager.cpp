#include "SpawnManager.h"
#include "SpawnVolume.h"
#include "Kismet/GameplayStatics.h"

ASpawnManager::ASpawnManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ASpawnManager::BeginPlay()
{
    Super::BeginPlay();

    if (TargetSpawnVolume == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("No SpawnVolume Linked!"));
        return;
    }

    if (SpawnDataTable == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("No DataTable Linked!"));
        return;
    }

    FString ContextString;
    TArray<FSpawnData*> AllRows;
    SpawnDataTable->GetAllRows<FSpawnData>(ContextString, AllRows);

    for (FSpawnData* RowData : AllRows)
    {
        if (RowData == nullptr || RowData->ActorClass == nullptr) continue;

        if (RowData->InitialSpawnCount > 0)
        {
            for (int32 i = 0; i < RowData->InitialSpawnCount; i++)
            {
                SpawnActor(RowData->ActorClass);
            }
        }

        if (RowData->SpawnInterval > 0.0f)
        {
            FTimerDelegate TimerDel;
            TimerDel.BindUObject(this, &ASpawnManager::SpawnActor, RowData->ActorClass);

            FTimerHandle TempHandle;
            GetWorld()->GetTimerManager().SetTimer(TempHandle, TimerDel, RowData->SpawnInterval, true);
        }
    }
}

void ASpawnManager::SetSpawningActive(bool bActive)
{
    bIsSpawningActive = bActive;
}

void ASpawnManager::SpawnActor(TSubclassOf<AActor> ClassToSpawn)
{
    if (!bIsSpawningActive) return;

    if (ClassToSpawn && TargetSpawnVolume)
    {
        FVector SpawnLoc = TargetSpawnVolume->GetRandomPointInVolume();
        FRotator RandomRot = FRotator(0, FMath::RandRange(0.f, 360.f), 0);
        AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(ClassToSpawn, SpawnLoc, RandomRot);

        if (SpawnedActor)
        {
            SpawnedActor->Tags.Add(TEXT("SpawnedObject"));
        }
    }
}

void ASpawnManager::CleanUpSpawnedObjects()
{
    TArray<AActor*> FoundActors;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), TEXT("SpawnedObject"), FoundActors);

    for (AActor* Actor : FoundActors)
    {
        if (Actor)
        {
            Actor->Destroy();
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("Cleaned up %d objects!"), FoundActors.Num());
}