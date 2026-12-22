#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaperFlipbookComponent.h"
#include "WitchCharacter.h"
#include "ObstacleBase.generated.h"

class UPaperFlipbookComponent;
class UBoxComponent;
class UNiagaraComponent;
class UAudioComponent;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AObstacleBase : public AActor
{
    GENERATED_BODY()

public:
    AObstacleBase();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Obstacle")
    void Initialize(EObstacleType InType, float InSpeed);

    UFUNCTION(BlueprintCallable, Category = "Obstacle")
    void SetObstacleSpeed(float InSpeed);

    UFUNCTION(BlueprintNativeEvent, Category = "Obstacle")
    void OnPlayerHit(AWitchCharacter* Witch);

    UFUNCTION(BlueprintCallable, Category = "Obstacle")
    void Deactivate();

    UFUNCTION(BlueprintPure, Category = "Obstacle")
    EObstacleType GetObstacleType() const { return ObstacleType; }

    UFUNCTION(BlueprintPure, Category = "Obstacle")
    bool IsActive() const { return bIsActive; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UPaperFlipbookComponent> ObstacleFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UBoxComponent> CollisionBox;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UNiagaraComponent> HitEffect;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UAudioComponent> HitSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle")
    EObstacleType ObstacleType = EObstacleType::CastleTower;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle")
    float BaseDamage = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle")
    float MoveSpeed = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle")
    bool bMovesVertically = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle")
    float VerticalAmplitude = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Obstacle")
    float VerticalFrequency = 1.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obstacle")
    bool bIsActive = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obstacle")
    float InitialZ = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obstacle")
    float LifeTime = 0.0f;

    // Animation flipbooks per type
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TMap<EObstacleType, TObjectPtr<UPaperFlipbook>> ObstacleFlipbooks;

    // Obstacle-specific behavior
    virtual void UpdateMovement(float DeltaTime);
    virtual void PlayHitEffect();
    virtual void PlayHitSound();
};