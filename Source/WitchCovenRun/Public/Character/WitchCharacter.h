#pragma once

#include "CoreMinimal.h"
#include "PaperCharacter.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "WitchCharacter.generated.h"

class UPaperFlipbookComponent;
class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
class UInputAction;
class UInputMappingContext;
class UWitchStatsComponent;
class UBroomComponent;
class UWitchAnimationComponent;

UENUM(BlueprintType)
enum class EWitchState : uint8
{
    Idle,
    Flying,
    Dashing,
    Hurt,
    Dead
};

UENUM(BlueprintType)
enum class EObstacleType : uint8
{
    CastleTower,
    Scarecrow,
    JackOLantern,
    BlackCat,
    FlyingOwl,
    JumpingToad
};

USTRUCT(BlueprintType)
struct FCustomizationData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    int32 BroomIndex = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    int32 CoatIndex = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    int32 HatIndex = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Customization")
    FString WitchName = TEXT("Luna");
};

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AWitchCharacter : public APaperCharacter
{
    GENERATED_BODY()

public:
    AWitchCharacter();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    // Input Actions
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    TObjectPtr<UInputMappingContext> DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    TObjectPtr<UInputAction> FlyAction;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    TObjectPtr<UInputAction> DashAction;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    TObjectPtr<UInputAction> PauseAction;

    // Character Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UPaperFlipbookComponent> WitchFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UCapsuleComponent> CollisionCapsule;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UWitchStatsComponent> WitchStats;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UBroomComponent> BroomComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UWitchAnimationComponent> AnimationComponent;

    // Movement Settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float BaseFlySpeed = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float MaxFlySpeed = 2000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float AccelerationRate = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float DecelerationRate = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float GravityScale = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float VerticalBounds = 400.0f;

    // Dash Settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
    float DashSpeed = 3000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
    float DashDuration = 0.3f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
    float DashCooldown = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
    bool bCanDash = true;

    // Gameplay
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    EWitchState CurrentState = EWitchState::Idle;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    float CurrentSpeed = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    int32 CurrentScore = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    int32 TotalCoins = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    FCustomizationData Customization;

    // Animation Flipbooks
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> IdleFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> FlyFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> DashFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> HurtFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> DeadFlipbook;

    // Input Functions
    UFUNCTION(BlueprintCallable, Category = "Input")
    void Fly(const FInputActionValue& Value);

    UFUNCTION(BlueprintCallable, Category = "Input")
    void Dash(const FInputActionValue& Value);

    UFUNCTION(BlueprintCallable, Category = "Input")
    void PauseGame(const FInputActionValue& Value);

    // Movement Functions
    UFUNCTION(BlueprintCallable, Category = "Movement")
    void UpdateFlight(float DeltaTime);

    UFUNCTION(BlueprintCallable, Category = "Movement")
    void ApplyVerticalInput(float Value);

    UFUNCTION(BlueprintCallable, Category = "Movement")
    void PerformDash();

    UFUNCTION(BlueprintCallable, Category = "Movement")
    void UpdateDash(float DeltaTime);

    // State Management
    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void SetWitchState(EWitchState NewState);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void TakeDamage(int32 DamageAmount);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void Heal(int32 HealAmount);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void AddScore(int32 Points);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void AddCoins(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void OnObstacleHit(EObstacleType ObstacleType);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void OnCoinCollected(int32 Value);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void OnPowerupCollected(FName PowerupType);

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void Die();

    UFUNCTION(BlueprintCallable, Category = "Gameplay")
    void RestartRun();

    // Customization
    UFUNCTION(BlueprintCallable, Category = "Customization")
    void ApplyCustomization(const FCustomizationData& NewCustomization);

    UFUNCTION(BlueprintCallable, Category = "Customization")
    void SetBroomIndex(int32 Index);

    UFUNCTION(BlueprintCallable, Category = "Customization")
    void SetCoatIndex(int32 Index);

    UFUNCTION(BlueprintCallable, Category = "Customization")
    void SetHatIndex(int32 Index);

    // Getters
    UFUNCTION(BlueprintPure, Category = "Gameplay")
    int32 GetCurrentScore() const { return CurrentScore; }

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    int32 GetTotalCoins() const { return TotalCoins; }

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    EWitchState GetCurrentState() const { return CurrentState; }

    UFUNCTION(BlueprintPure, Category = "Gameplay")
    float GetCurrentSpeed() const { return CurrentSpeed; }

    UFUNCTION(BlueprintPure, Category = "Customization")
    FCustomizationData GetCustomization() const { return Customization; }

protected:
    float DashTimer = 0.0f;
    float DashCooldownTimer = 0.0f;
    bool bIsDashing = false;
    float VerticalInput = 0.0f;
    FVector DashDirection;
    int32 MaxHealth = 3;
    int32 CurrentHealth = 3;
    bool bInvincible = false;
    float InvincibilityTimer = 0.0f;
    float InvincibilityDuration = 1.5f;
};