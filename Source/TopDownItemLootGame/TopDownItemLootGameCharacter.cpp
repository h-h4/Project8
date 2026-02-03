#include "TopDownItemLootGameCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Projectile.h"

ATopDownItemLootGameCharacter::ATopDownItemLootGameCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
    GetCharacterMovement()->bConstrainToPlane = true;
    GetCharacterMovement()->bSnapToPlaneAtStart = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->SetUsingAbsoluteRotation(true);
    CameraBoom->TargetArmLength = 1200.f;
    CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
    CameraBoom->bDoCollisionTest = false;

    TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
    TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    TopDownCameraComponent->bUsePawnControlRotation = false;

    CurrentHealth = MaxHealth;
}

void ATopDownItemLootGameCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }
}

void ATopDownItemLootGameCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        FHitResult HitResult;
        if (PC->GetHitResultUnderCursor(ECC_Visibility, true, HitResult))
        {
            FVector TargetLocation = HitResult.Location;
            FVector MyLocation = GetActorLocation();
            TargetLocation.Z = MyLocation.Z;

            FVector Direction = (TargetLocation - MyLocation).GetSafeNormal();
            SetActorRotation(Direction.Rotation());
        }
    }
}

float ATopDownItemLootGameCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    ActualDamage = FMath::Min(ActualDamage, CurrentHealth);
    CurrentHealth -= ActualDamage;

    UE_LOG(LogTemp, Warning, TEXT("Ouch! Took %f Damage. HP: %f"), ActualDamage, CurrentHealth);

    if (CurrentHealth <= 0.0f)
    {
        UE_LOG(LogTemp, Error, TEXT("Player Died!"));
    }
    return ActualDamage;
}

void ATopDownItemLootGameCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATopDownItemLootGameCharacter::Move);

        EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ATopDownItemLootGameCharacter::Fire);
    }
}

void ATopDownItemLootGameCharacter::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (bIsInputReversed)
    {
        MovementVector *= -1.0f;
    }

    if (Controller != nullptr)
    {
        const FVector ForwardDirection = FVector::ForwardVector;
        const FVector RightDirection = FVector::RightVector;

        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void ATopDownItemLootGameCharacter::Fire()
{
    UE_LOG(LogTemp, Warning, TEXT("[DEBUG] Fire Input Received!"));

    if (bHasWeapon)
    {
        UE_LOG(LogTemp, Warning, TEXT("[DEBUG] Has Weapon: TRUE"));

        if (ProjectileClass)
        {
            FireWeapon();
            UE_LOG(LogTemp, Warning, TEXT("[DEBUG] FireWeapon Called!"));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("[ERROR] ProjectileClass is NULL! Check BP_TopDownCharacter!"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("[DEBUG] No Weapon... Eat the Item first!"));
    }
}

void ATopDownItemLootGameCharacter::FireWeapon()
{
    if (ProjectileClass)
    {
        FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 200.0f;
        FRotator SpawnRotation = GetActorRotation();

        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.Instigator = GetInstigator();

        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        GetWorld()->SpawnActor<AProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);
    }
}

void ATopDownItemLootGameCharacter::Heal(float Amount)
{
    CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
    UE_LOG(LogTemp, Warning, TEXT("Healed! HP: %f"), CurrentHealth);
}

void ATopDownItemLootGameCharacter::BoostSpeed(float Multiplier, float Duration)
{
    GetCharacterMovement()->MaxWalkSpeed *= Multiplier;
    GetWorld()->GetTimerManager().SetTimer(SpeedTimerHandle, this, &ATopDownItemLootGameCharacter::ResetSpeed, Duration, false);
}
void ATopDownItemLootGameCharacter::ResetSpeed() { GetCharacterMovement()->MaxWalkSpeed = 600.f; }

void ATopDownItemLootGameCharacter::ReverseInput(float Duration)
{
    bIsInputReversed = true;
    GetWorld()->GetTimerManager().SetTimer(InputReverseTimerHandle, this, &ATopDownItemLootGameCharacter::ResetInput, Duration, false);
    UE_LOG(LogTemp, Error, TEXT("Curse! Moves Reversed!"));
}
void ATopDownItemLootGameCharacter::ResetInput() { bIsInputReversed = false; }

void ATopDownItemLootGameCharacter::EquipWeapon(float Duration)
{
    bHasWeapon = true;
    GetWorld()->GetTimerManager().SetTimer(WeaponTimerHandle, this, &ATopDownItemLootGameCharacter::ResetWeapon, Duration, false);
    UE_LOG(LogTemp, Warning, TEXT("Gun Mode ON! Press Spacebar!"));
}

void ATopDownItemLootGameCharacter::ResetWeapon()
{
    bHasWeapon = false;
    UE_LOG(LogTemp, Warning, TEXT("Gun Mode OFF."));
}