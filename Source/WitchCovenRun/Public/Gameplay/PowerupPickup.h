#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaperFlipbookComponent.h"
#include "PowerupPickup.generated.h"

class UPaperFlipbookComponent;
class USphereComponent;
class UNiagaraComponent;
class UAudioComponent;
class AWitchCharacter;

UENUM(BlueprintType)
enum class EPowerupType : uint8
{
    Shield,
    SpeedBoost,
    CoinMagnet,
    DoubleCoins,
    ExtraLife
};

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API APowerupPickup : public AActor
{
    GENERATED_BODY()

public:
    APowerupPickup();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Pickup")
    void Initialize(EPowerupType InType, float InSpeed);

    UFUNCTION(BlueprintNativeEvent, Category = "Pickup")
    void OnCollected(AWitchCharacter* Witch);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UPaperFlipbookComponent> PowerupFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<USphereComponent> CollectionSphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UNiagaraComponent> CollectEffect;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UAudioComponent> CollectSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    EPowerupType PowerupType = EPowerupType::Shield;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float MoveSpeed = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float Duration = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float BobAmplitude = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float BobFrequency = 1.5f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
    float InitialZ = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
    float LifeTime = 0.0f;

    // Animation per type
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TMap<EPowerupType, TObjectPtr<UPaperFlipbook>> PowerupFlipbooks;

    bool bIsCollected = false;
};