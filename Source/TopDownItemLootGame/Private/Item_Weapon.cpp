// Fill out your copyright notice in the Description page of Project Settings.


#include "Item_Weapon.h"
#include "TopDownItemLootGame/TopDownItemLootGameCharacter.h"


AItem_Weapon::AItem_Weapon()
{
    WeaponDuration = 15.0f;
}

void AItem_Weapon::ActivateItemEffect(ATopDownItemLootGameCharacter* Player)
{
    if (Player)
    {
        Player->EquipWeapon(WeaponDuration);
        UE_LOG(LogTemp, Warning, TEXT("Picked up Weapon Item! Gun Mode for %.1f seconds."), WeaponDuration);
    }
}