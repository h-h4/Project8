// Fill out your copyright notice in the Description page of Project Settings.


#include "TopDownHUD.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "TopDownItemLootGame/TopDownItemLootGameCharacter.h"
#include "TopDownItemLootGame/TopDownItemLootGameGameMode.h"

void UTopDownHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    ATopDownItemLootGameCharacter* Player = Cast<ATopDownItemLootGameCharacter>(GetOwningPlayerPawn());
    if (Player && HealthBar)
    {
        float HPPercent = Player->CurrentHealth / Player->MaxHealth;
        HealthBar->SetPercent(HPPercent);
    }

    ATopDownItemLootGameGameMode* GameMode = Cast<ATopDownItemLootGameGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
    if (GameMode)
    {
        if (TimeText)
        {
            TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.0f"), GameMode->RoundTimer)));
        }

        if (RoundText)
        {
            RoundText->SetText(FText::FromString(FString::Printf(TEXT("Round: %d"), GameMode->CurrentRound)));
        }
    }
}