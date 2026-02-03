// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseItem.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TopDownItemLootGame/TopDownItemLootGameCharacter.h"

ABaseItem::ABaseItem()
{
    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
    RootComponent = CollisionComp;
    CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnOverlap);

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ABaseItem::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    ATopDownItemLootGameCharacter* Player = Cast<ATopDownItemLootGameCharacter>(OtherActor);
    if (Player)
    {
        ActivateItemEffect(Player);
        Destroy();
    }
}