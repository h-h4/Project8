// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemy.generated.h"

UCLASS()
class TOPDOWNITEMLOOTGAME_API AEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemy();

protected:
	UPROPERTY(VisibleAnywhere, Category = "AI")
	class AActor* TargetActor;

	FTimerHandle PathTimerHandle;

	void UpdatePath();

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

public:	
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth = 30.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentHealth;

	// 데미지 받는 함수 (Override)
	virtual float TakeDamage(float DamageAmount, 
		struct FDamageEvent 
		const& DamageEvent, 
		class AController* EventInstigator, 
		AActor* DamageCauser) override;
};
