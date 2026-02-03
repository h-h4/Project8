// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

UCLASS()
class TOPDOWNITEMLOOTGAME_API AProjectile : public AActor
{
    GENERATED_BODY()

public:
    AProjectile();

protected:
    UPROPERTY(VisibleAnywhere, Category = "Projectile")
    TObjectPtr<class USphereComponent> CollisionComp;

    UPROPERTY(VisibleAnywhere, Category = "Projectile")
    TObjectPtr<class UStaticMeshComponent> MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Movement")
    TObjectPtr<class UProjectileMovementComponent> ProjectileMovement;

    UFUNCTION()
    void OnOverlap(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);
};