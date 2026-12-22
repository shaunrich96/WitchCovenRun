#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaperFlipbookComponent.h"
#include "CoinPickup.generated.h"

class UPaperFlipbookComponent;
class USphereComponent;
class UNiagaraComponent;
class UAudioComponent;
class AWitchCharacter;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API ACoinPickup : public AActor
{
    GENERATED_BODY()

public:
    ACoinPickup();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Pickup")
    void Initialize(int32 InValue, float InSpeed);

    UFUNCTION(BlueprintNativeEvent, Category = "Pickup")
    void OnCollected(AWitchCharacter* Witch);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UPaperFlipbookComponent> CoinFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<USphereComponent> CollectionSphere;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UNiagaraComponent> CollectEffect;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UAudioComponent> CollectSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    int32 CoinValue = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float MoveSpeed = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float BobAmplitude = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
    float BobFrequency = 2.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
    float InitialZ = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
    float LifeTime = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> CoinSpinFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> CoinGlowFlipbook;

    bool bIsCollected = false;
};