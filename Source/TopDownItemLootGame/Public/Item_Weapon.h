// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "Item_Weapon.generated.h"


UCLASS()
class TOPDOWNITEMLOOTGAME_API AItem_Weapon : public ABaseItem
{
	GENERATED_BODY()
public:
    AItem_Weapon();

protected:
    virtual void ActivateItemEffect(class ATopDownItemLootGameCharacter* Player) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
    float WeaponDuration = 10.0f;

};
