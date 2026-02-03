// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "Item_HealthPotion.generated.h"

/**
 * 
 */
UCLASS()
class TOPDOWNITEMLOOTGAME_API AItem_HealthPotion : public ABaseItem
{
	GENERATED_BODY()

protected:

	virtual void ActivateItemEffect(class ATopDownItemLootGameCharacter* Player) override;
};

