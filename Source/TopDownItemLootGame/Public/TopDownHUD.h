// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TopDownHUD.generated.h"

/**
 * 
 */
UCLASS()
class TOPDOWNITEMLOOTGAME_API UTopDownHUD : public UUserWidget
{
    GENERATED_BODY()

public:

    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

protected:

    UPROPERTY(meta = (BindWidget))
    class UProgressBar* HealthBar;


    UPROPERTY(meta = (BindWidget))
    class UTextBlock* TimeText;


    UPROPERTY(meta = (BindWidget))
    class UTextBlock* RoundText;
};