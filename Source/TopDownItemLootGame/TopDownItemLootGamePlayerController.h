#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TopDownItemLootGamePlayerController.generated.h"

UCLASS()
class ATopDownItemLootGamePlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ATopDownItemLootGamePlayerController();
    virtual void BeginPlay() override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<class UUserWidget> HUDWidgetClass;

    UPROPERTY()
    class UUserWidget* HUDWidgetInstance;
};