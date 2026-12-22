#pragma once

#include "CoreMinimal.h"
#include "Obstacles/ObstacleBase.h"
#include "JumpingToadObstacle.generated.h"

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AJumpingToadObstacle : public AObstacleBase
{
    GENERATED_BODY()

public:
    AJumpingToadObstacle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void UpdateMovement(float DeltaTime) override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Toad")
    float JumpInterval = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Toad")
    float JumpHeight = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Toad")
    float JumpDuration = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Toad")
    float GroundY = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Toad")
    bool bIsJumping = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Toad")
    float JumpTimer = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Toad")
    float JumpPhase = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> IdleFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> JumpFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> LandFlipbook;
};