// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TopDownItemLootGame/TopDownItemLootGameCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

// Sets default values
AEnemy::AEnemy()
{
    PrimaryActorTick.bCanEverTick = false;
    CurrentHealth = MaxHealth;

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 600.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 350.f;
}

void AEnemy::BeginPlay()
{
    Super::BeginPlay();

    CurrentHealth = MaxHealth;

    TargetActor = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

    GetWorld()->GetTimerManager().SetTimer(
        PathTimerHandle,
        this,
        &AEnemy::UpdatePath,
        0.5f,
        true);
}

void AEnemy::UpdatePath()
{
    if (TargetActor && GetController())
    {
        UAIBlueprintHelperLibrary::SimpleMoveToActor(GetController(), TargetActor);
    }
}

void AEnemy::NotifyActorBeginOverlap(AActor* OtherActor)
{
    Super::NotifyActorBeginOverlap(OtherActor);

    ATopDownItemLootGameCharacter* PlayerCharacter = Cast<ATopDownItemLootGameCharacter>(OtherActor);
    if (PlayerCharacter)
    {
        UGameplayStatics::ApplyDamage(
            PlayerCharacter,
            10.0f,
            GetController(),
            this,
            UDamageType::StaticClass()
        );
    }
}

float AEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    CurrentHealth -= ActualDamage;
    UE_LOG(LogTemp, Warning, TEXT("Enemy Hit! HP: %f"), CurrentHealth);

    if (CurrentHealth <= 0.0f)
    {
        Destroy();
    }

    return ActualDamage;
}
