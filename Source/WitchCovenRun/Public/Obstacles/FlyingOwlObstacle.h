#pragma once

#include "CoreMinimal.h"
#include "Obstacles/ObstacleBase.h"
#include "FlyingOwlObstacle.generated.h"

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AFlyingOwlObstacle : public AObstacleBase
{
    GENERATED_BODY()

public:
    AFlyingOwlObstacle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void UpdateMovement(float DeltaTime) override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Owl")
    EOwlPattern FlightPattern = EOwlPattern::Straight;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Owl")
    float PatrolAmplitude = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Owl")
    float PatrolFrequency = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Owl")
    float DiveSpeed = 1500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Owl")
    float DiveDistance = 300.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Owl")
    float PatrolPhase = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Owl")
    bool bIsDiving = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Owl")
    float DiveStartZ = 0.0f;

    UENUM(BlueprintType)
    enum class EOwlPattern : uint8
    {
        Straight,
        SineWave,
        Patrol,
        DiveBomb
    };
};