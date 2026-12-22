#include "Character/WitchCharacter.h"
#include "Components/WitchStatsComponent.h"
#include "Components/BroomComponent.h"
#include "Components/WitchAnimationComponent.h"
#include "Gameplay/WitchGameMode.h"
#include "Gameplay/ObstacleBase.h"
#include "Gameplay/CoinPickup.h"
#include "Gameplay/PowerupPickup.h"
#include "UI/WitchHUD.h"
#include "UI/WitchPauseMenu.h"
#include "UI/WitchGameOverMenu.h"
#include "Systems/WitchSaveGame.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PaperFlipbookComponent.h"
#include "Kismet/GameplayStatics.h"

AWitchCharacter::AWitchCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    // Set up capsule collision
    CollisionCapsule = GetCapsuleComponent();
    CollisionCapsule->SetCapsuleSize(32.0f, 64.0f);
    CollisionCapsule->SetCollisionProfileName(TEXT("Pawn"));

    // Create Witch Flipbook
    WitchFlipbook = GetSprite();
    WitchFlipbook->SetCollisionProfileName(TEXT("NoCollision"));

    // Camera Boom
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 800.0f;
    CameraBoom->SetRelativeRotation(FRotator(-30.0f, 0.0f, 0.0f));
    CameraBoom->bDoCollisionTest = false;
    CameraBoom->bInheritPitch = false;
    CameraBoom->bInheritYaw = false;
    CameraBoom->bInheritRoll = false;

    // Follow Camera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    FollowCamera->ProjectionMode = ECameraProjectionMode::Orthographic;
    FollowCamera->OrthoWidth = 1024.0f;

    // Character Movement
    GetCharacterMovement()->GravityScale = GravityScale;
    GetCharacterMovement()->MaxWalkSpeed = BaseFlySpeed;
    GetCharacterMovement()->MaxFlySpeed = MaxFlySpeed;
    GetCharacterMovement()->SetMovementMode(MOVE_Flying);

    // Components
    WitchStats = CreateDefaultSubobject<UWitchStatsComponent>(TEXT("WitchStats"));
    BroomComponent = CreateDefaultSubobject<UBroomComponent>(TEXT("BroomComponent"));
    AnimationComponent = CreateDefaultSubobject<UWitchAnimationComponent>(TEXT("AnimationComponent"));

    // Default State
    CurrentState = EWitchState::Idle;
    CurrentSpeed = 0.0f;
    CurrentHealth = MaxHealth;
}

void AWitchCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Set up Enhanced Input
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }

    // Load save data
    UWitchSaveGame* SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("WitchCovenSave"), 0));
    if (SaveGame)
    {
        TotalCoins = SaveGame->TotalCoins;
        Customization = SaveGame->Customization;
        ApplyCustomization(Customization);
    }

    // Initialize animation
    if (AnimationComponent)
    {
        AnimationComponent->Initialize(this);
    }

    // Start flying automatically
    SetWitchState(EWitchState::Flying);
}

void AWitchCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    switch (CurrentState)
    {
        case EWitchState::Flying:
            UpdateFlight(DeltaTime);
            break;
        case EWitchState::Dashing:
            UpdateDash(DeltaTime);
            break;
        case EWitchState::Hurt:
            // Handle invincibility frames
            if (bInvincible)
            {
                InvincibilityTimer -= DeltaTime;
                if (InvincibilityTimer <= 0.0f)
                {
                    bInvincible = false;
                    SetWitchState(EWitchState::Flying);
                }
            }
            break;
    }

    // Update dash cooldown
    if (!bCanDash)
    {
        DashCooldownTimer -= DeltaTime;
        if (DashCooldownTimer <= 0.0f)
        {
            bCanDash = true;
        }
    }
}

void AWitchCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (FlyAction)
        {
            EnhancedInput->BindAction(FlyAction, ETriggerEvent::Triggered, this, &AWitchCharacter::Fly);
        }
        if (DashAction)
        {
            EnhancedInput->BindAction(DashAction, ETriggerEvent::Started, this, &AWitchCharacter::Dash);
        }
        if (PauseAction)
        {
            EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this, &AWitchCharacter::PauseGame);
        }
    }
}

void AWitchCharacter::Fly(const FInputActionValue& Value)
{
    if (CurrentState == EWitchState::Dead) return;

    float AxisValue = Value.Get<float>();
    ApplyVerticalInput(AxisValue);
}

void AWitchCharacter::ApplyVerticalInput(float Value)
{
    VerticalInput = FMath::Clamp(Value, -1.0f, 1.0f);

    // Add vertical movement
    FVector Velocity = GetVelocity();
    Velocity.Z = VerticalInput * BaseFlySpeed * 0.5f;
    SetActorLocation(GetActorLocation() + FVector(0, 0, Velocity.Z * GetWorld()->GetDeltaSeconds()), true);

    // Clamp to vertical bounds
    FVector Location = GetActorLocation();
    Location.Z = FMath::Clamp(Location.Z, -VerticalBounds, VerticalBounds);
    SetActorLocation(Location);
}

void AWitchCharacter::UpdateFlight(float DeltaTime)
{
    // Constant forward movement
    CurrentSpeed = FMath::FInterpTo(CurrentSpeed, BaseFlySpeed, DeltaTime, AccelerationRate / 100.0f);
    FVector Location = GetActorLocation();
    Location.X += CurrentSpeed * DeltaTime;
    SetActorLocation(Location);

    // Apply vertical input continuously
    if (FMath::Abs(VerticalInput) > 0.1f)
    {
        Location.Z += VerticalInput * BaseFlySpeed * 0.5f * DeltaTime;
        Location.Z = FMath::Clamp(Location.Z, -VerticalBounds, VerticalBounds);
        SetActorLocation(Location);
    }

    // Update animation
    if (AnimationComponent)
    {
        AnimationComponent->UpdateFlightAnimation(DeltaTime, VerticalInput);
    }
}

void AWitchCharacter::Dash(const FInputActionValue& Value)
{
    if (!bCanDash || CurrentState == EWitchState::Dead || CurrentState == EWitchState::Dashing) return;

    PerformDash();
}

void AWitchCharacter::PerformDash()
{
    bCanDash = false;
    DashCooldownTimer = DashCooldown;
    bIsDashing = true;
    DashTimer = DashDuration;
    DashDirection = GetActorForwardVector();

    SetWitchState(EWitchState::Dashing);

    // Play dash effect
    if (BroomComponent)
    {
        BroomComponent->ActivateDashEffect();
    }
}

void AWitchCharacter::UpdateDash(float DeltaTime)
{
    DashTimer -= DeltaTime;

    // Move forward at dash speed
    FVector Location = GetActorLocation();
    Location += DashDirection * DashSpeed * DeltaTime;
    SetActorLocation(Location);

    if (DashTimer <= 0.0f)
    {
        bIsDashing = false;
        SetWitchState(EWitchState::Flying);
    }
}

void AWitchCharacter::SetWitchState(EWitchState NewState)
{
    CurrentState = NewState;

    switch (NewState)
    {
        case EWitchState::Idle:
            if (WitchFlipbook && IdleFlipbook)
            {
                WitchFlipbook->SetFlipbook(IdleFlipbook);
            }
            break;
        case EWitchState::Flying:
            if (WitchFlipbook && FlyFlipbook)
            {
                WitchFlipbook->SetFlipbook(FlyFlipbook);
            }
            break;
        case EWitchState::Dashing:
            if (WitchFlipbook && DashFlipbook)
            {
                WitchFlipbook->SetFlipbook(DashFlipbook);
            }
            break;
        case EWitchState::Hurt:
            if (WitchFlipbook && HurtFlipbook)
            {
                WitchFlipbook->SetFlipbook(HurtFlipbook);
            }
            break;
        case EWitchState::Dead:
            if (WitchFlipbook && DeadFlipbook)
            {
                WitchFlipbook->SetFlipbook(DeadFlipbook);
            }
            break;
    }

    if (AnimationComponent)
    {
        AnimationComponent->OnStateChanged(NewState);
    }
}

void AWitchCharacter::TakeDamage(int32 DamageAmount)
{
    if (bInvincible || CurrentState == EWitchState::Dead) return;

    CurrentHealth -= DamageAmount;
    CurrentHealth = FMath::Max(CurrentHealth, 0);

    if (CurrentHealth <= 0)
    {
        Die();
    }
    else
    {
        bInvincible = true;
        InvincibilityTimer = InvincibilityDuration;
        SetWitchState(EWitchState::Hurt);

        // Screen shake / knockback
        AddActorWorldOffset(FVector(-100.0f, 0.0f, 0.0f), true);
    }

    // Update HUD
    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        if (UWitchHUD* HUD = Cast<UWitchHUD>(GameMode->GetHUD()))
        {
            HUD->UpdateHealth(CurrentHealth);
        }
    }
}

void AWitchCharacter::Heal(int32 HealAmount)
{
    CurrentHealth = FMath::Min(CurrentHealth + HealAmount, MaxHealth);

    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        if (UWitchHUD* HUD = Cast<UWitchHUD>(GameMode->GetHUD()))
        {
            HUD->UpdateHealth(CurrentHealth);
        }
    }
}

void AWitchCharacter::AddScore(int32 Points)
{
    CurrentScore += Points;

    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        if (UWitchHUD* HUD = Cast<UWitchHUD>(GameMode->GetHUD()))
        {
            HUD->UpdateScore(CurrentScore);
        }
    }
}

void AWitchCharacter::AddCoins(int32 Amount)
{
    TotalCoins += Amount;

    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        if (UWitchHUD* HUD = Cast<UWitchHUD>(GameMode->GetHUD()))
        {
            HUD->UpdateCoins(TotalCoins);
        }
    }
}

void AWitchCharacter::OnObstacleHit(EObstacleType ObstacleType)
{
    int32 Damage = 1;

    switch (ObstacleType)
    {
        case EObstacleType::CastleTower: Damage = 2; break;
        case EObstacleType::Scarecrow: Damage = 1; break;
        case EObstacleType::JackOLantern: Damage = 1; break;
        case EObstacleType::BlackCat: Damage = 1; break;
        case EObstacleType::FlyingOwl: Damage = 1; break;
        case EObstacleType::JumpingToad: Damage = 1; break;
    }

    TakeDamage(Damage);
}

void AWitchCharacter::OnCoinCollected(int32 Value)
{
    AddCoins(Value);
    AddScore(Value * 10);
}

void AWitchCharacter::OnPowerupCollected(FName PowerupType)
{
    if (PowerupType == TEXT("Shield"))
    {
        bInvincible = true;
        InvincibilityTimer = 5.0f;
    }
    else if (PowerupType == TEXT("SpeedBoost"))
    {
        BaseFlySpeed *= 1.5f;
        FTimerHandle TimerHandle;
        GetWorldTimerManager().SetTimer(TimerHandle, [this]() { BaseFlySpeed /= 1.5f; }, 5.0f, false);
    }
    else if (PowerupType == TEXT("CoinMagnet"))
    {
        // Implement coin magnet logic
    }
    else if (PowerupType == TEXT("DoubleCoins"))
    {
        // Implement double coins logic
    }
}

void AWitchCharacter::Die()
{
    SetWitchState(EWitchState::Dead);
    GetCharacterMovement()->StopMovementImmediately();

    // Save high score
    UWitchSaveGame* SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("WitchCovenSave"), 0));
    if (!SaveGame)
    {
        SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::CreateSaveGameObject(UWitchSaveGame::StaticClass()));
    }

    if (SaveGame)
    {
        SaveGame->TotalCoins = TotalCoins;
        SaveGame->Customization = Customization;
        if (CurrentScore > SaveGame->HighScore)
        {
            SaveGame->HighScore = CurrentScore;
        }
        UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("WitchCovenSave"), 0);
    }

    // Show game over menu
    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->ShowGameOverMenu();
    }
}

void AWitchCharacter::RestartRun()
{
    CurrentScore = 0;
    CurrentHealth = MaxHealth;
    CurrentSpeed = 0.0f;
    VerticalInput = 0.0f;
    bInvincible = false;
    bCanDash = true;
    DashCooldownTimer = 0.0f;

    SetActorLocation(FVector(0, 0, 0));
    SetWitchState(EWitchState::Flying);

    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->RestartGame();
    }
}

void AWitchCharacter::ApplyCustomization(const FCustomizationData& NewCustomization)
{
    Customization = NewCustomization;

    if (BroomComponent)
    {
        BroomComponent->SetBroomStyle(Customization.BroomIndex);
    }

    if (AnimationComponent)
    {
        AnimationComponent->SetCoatStyle(Customization.CoatIndex);
        AnimationComponent->SetHatStyle(Customization.HatIndex);
    }
}

void AWitchCharacter::SetBroomIndex(int32 Index)
{
    Customization.BroomIndex = Index;
    if (BroomComponent)
    {
        BroomComponent->SetBroomStyle(Index);
    }
}

void AWitchCharacter::SetCoatIndex(int32 Index)
{
    Customization.CoatIndex = Index;
    if (AnimationComponent)
    {
        AnimationComponent->SetCoatStyle(Index);
    }
}

void AWitchCharacter::SetHatIndex(int32 Index)
{
    Customization.HatIndex = Index;
    if (AnimationComponent)
    {
        AnimationComponent->SetHatStyle(Index);
    }
}

void AWitchCharacter::PauseGame(const FInputActionValue& Value)
{
    if (AWitchGameMode* GameMode = Cast<AWitchGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->TogglePause();
    }
}