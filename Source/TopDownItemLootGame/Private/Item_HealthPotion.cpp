// Fill out your copyright notice in the Description page of Project Settings.


#include "Item_HealthPotion.h"
#include "TopDownItemLootGame/TopDownItemLootGameCharacter.h"

void AItem_HealthPotion::ActivateItemEffect(ATopDownItemLootGameCharacter* Player)
{
    if (Player)
    {
        Player->Heal(30.0f);

        Player->BoostSpeed(1.5f, 3.0f);
    }
}
