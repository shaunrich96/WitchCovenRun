#include "Components/WitchAnimationComponent.h"
#include "Character/WitchCharacter.h"
#include "PaperFlipbookComponent.h"
#include "PaperFlipbook.h"
#include "Kismet/KismetMathLibrary.h"

UWitchAnimationComponent::UWitchAnimationComponent()
{
    PrimaryComponentTick.bCanEverTick = true;

    // Create coat and hat flipbook components
    CoatFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("CoatFlipbook"));
    CoatFlipbook->SetupAttachment(GetOwner()->GetRootComponent());
    CoatFlipbook->SetRelativeLocation(FVector(0.0f, 2.0f, 0.0f));
    CoatFlipbook->SetCollisionProfileName(TEXT("NoCollision"));

    HatFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("HatFlipbook"));
    HatFlipbook->SetupAttachment(GetOwner()->GetRootComponent());
    HatFlipbook->SetRelativeLocation(FVector(0.0f, 3.0f, 40.0f));
    HatFlipbook->SetCollisionProfileName(TEXT("NoCollision"));
}

void UWitchAnimationComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UWitchAnimationComponent::Initialize(AWitchCharacter* InWitch)
{
    WitchOwner = InWitch;

    if (WitchOwner)
    {
        WitchFlipbook = WitchOwner->GetSprite();

        // Initialize coat and hat with default styles
        if (CoatIdleFlipbooks.IsValidIndex(0))
        {
            CoatFlipbook->SetFlipbook(CoatIdleFlipbooks[0]);
        }
        if (HatIdleFlipbooks.IsValidIndex(0))
        {
            HatFlipbook->SetFlipbook(HatIdleFlipbooks[0]);
        }
    }
}

void UWitchAnimationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (WitchOwner && WitchOwner->GetCurrentState() == EWitchState::Flying)
    {
        UpdateJigglePhysics(DeltaTime);
        UpdateCoatAnimation(DeltaTime);
        UpdateHatAnimation(DeltaTime);
    }
}

void UWitchAnimationComponent::UpdateFlightAnimation(float DeltaTime, float VerticalInput)
{
    if (!WitchOwner || !WitchFlipbook) return;

    EWitchState State = WitchOwner->GetCurrentState();

    if (State == EWitchState::Flying)
    {
        // Main witch flipbook handled by state change
        // Update coat and hat to match
        if (CoatFlyFlipbooks.IsValidIndex(CurrentCoatIndex))
        {
            CoatFlipbook->SetFlipbook(CoatFlyFlipbooks[CurrentCoatIndex]);
        }
        if (HatFlyFlipbooks.IsValidIndex(CurrentHatIndex))
        {
            HatFlipbook->SetFlipbook(HatFlyFlipbooks[CurrentHatIndex]);
        }
    }
}

void UWitchAnimationComponent::OnStateChanged(EWitchState NewState)
{
    if (!WitchOwner) return;

    // Coat and hat follow main witch state
    switch (NewState)
    {
        case EWitchState::Idle:
            if (CoatIdleFlipbooks.IsValidIndex(CurrentCoatIndex))
            {
                CoatFlipbook->SetFlipbook(CoatIdleFlipbooks[CurrentCoatIndex]);
            }
            if (HatIdleFlipbooks.IsValidIndex(CurrentHatIndex))
            {
                HatFlipbook->SetFlipbook(HatIdleFlipbooks[CurrentHatIndex]);
            }
            break;
        case EWitchState::Flying:
            if (CoatFlyFlipbooks.IsValidIndex(CurrentCoatIndex))
            {
                CoatFlipbook->SetFlipbook(CoatFlyFlipbooks[CurrentCoatIndex]);
            }
            if (HatFlyFlipbooks.IsValidIndex(CurrentHatIndex))
            {
                HatFlipbook->SetFlipbook(HatFlyFlipbooks[CurrentHatIndex]);
            }
            break;
        case EWitchState::Dashing:
            // Could add dash-specific coat/hat animations
            break;
        case EWitchState::Hurt:
            // Could add hurt animations
            break;
        case EWitchState::Dead:
            // Could add dead animations
            break;
    }
}

void UWitchAnimationComponent::SetCoatStyle(int32 StyleIndex)
{
    StyleIndex = FMath::Clamp(StyleIndex, 0, CoatIdleFlipbooks.Num() - 1);
    CurrentCoatIndex = StyleIndex;

    if (WitchOwner)
    {
        EWitchState State = WitchOwner->GetCurrentState();
        if (State == EWitchState::Idle || State == EWitchState::Hurt || State == EWitchState::Dead)
        {
            if (CoatIdleFlipbooks.IsValidIndex(StyleIndex))
            {
                CoatFlipbook->SetFlipbook(CoatIdleFlipbooks[StyleIndex]);
            }
        }
        else
        {
            if (CoatFlyFlipbooks.IsValidIndex(StyleIndex))
            {
                CoatFlipbook->SetFlipbook(CoatFlyFlipbooks[StyleIndex]);
            }
        }
    }
}

void UWitchAnimationComponent::SetHatStyle(int32 StyleIndex)
{
    StyleIndex = FMath::Clamp(StyleIndex, 0, HatIdleFlipbooks.Num() - 1);
    CurrentHatIndex = StyleIndex;

    if (WitchOwner)
    {
        EWitchState State = WitchOwner->GetCurrentState();
        if (State == EWitchState::Idle || State == EWitchState::Hurt || State == EWitchState::Dead)
        {
            if (HatIdleFlipbooks.IsValidIndex(StyleIndex))
            {
                HatFlipbook->SetFlipbook(HatIdleFlipbooks[StyleIndex]);
            }
        }
        else
        {
            if (HatFlyFlipbooks.IsValidIndex(StyleIndex))
            {
                HatFlipbook->SetFlipbook(HatFlyFlipbooks[StyleIndex]);
            }
        }
    }
}

void UWitchAnimationComponent::ApplyCustomization(int32 CoatIndex, int32 HatIndex)
{
    SetCoatStyle(CoatIndex);
    SetHatStyle(HatIndex);
}

void UWitchAnimationComponent::UpdateJigglePhysics(float DeltaTime)
{
    JiggleTime += DeltaTime;

    if (!WitchFlipbook) return;

    // Breathing bob
    float Breath = FMath::Sin(JiggleTime * BreathFrequency * 2.0f * PI) * BreathAmplitude;

    // Hair sway
    float HairOffset = FMath::Sin(JiggleTime * HairFrequency * 2.0f * PI) * HairAmplitude;

    // Cloth sway (coat)
    float ClothOffset = FMath::Sin(JiggleTime * ClothFrequency * 2.0f * PI + PI * 0.5f) * ClothAmplitude;

    // Apply subtle transforms to flipbook components
    // Note: In practice, this would be done via material parameters or vertex animation
    // For Paper2D, we can offset the component slightly
    if (CoatFlipbook)
    {
        FVector CoatLoc = CoatFlipbook->GetRelativeLocation();
        CoatLoc.X = ClothOffset * 0.5f;
        CoatLoc.Z = Breath * 0.3f;
        CoatFlipbook->SetRelativeLocation(CoatLoc);
    }

    if (HatFlipbook)
    {
        FVector HatLoc = HatFlipbook->GetRelativeLocation();
        HatLoc.X = HairOffset * 0.3f;
        HatLoc.Z = Breath * 0.2f;
        HatFlipbook->SetRelativeLocation(HatLoc);
    }
}

void UWitchAnimationComponent::UpdateCoatAnimation(float DeltaTime)
{
    // Additional coat-specific animation logic
    // Could add fluttering based on speed
    if (WitchOwner)
    {
        float Speed = WitchOwner->GetCurrentSpeed();
        float PlayRate = FMath::Clamp(Speed / 800.0f, 0.8f, 1.5f);

        if (CoatFlipbook)
        {
            CoatFlipbook->SetPlayRate(PlayRate);
        }
    }
}

void UWitchAnimationComponent::UpdateHatAnimation(float DeltaTime)
{
    // Additional hat-specific animation logic
    if (WitchOwner)
    {
        float Speed = WitchOwner->GetCurrentSpeed();
        float PlayRate = FMath::Clamp(Speed / 800.0f, 0.8f, 1.5f);

        if (HatFlipbook)
        {
            HatFlipbook->SetPlayRate(PlayRate);
        }
    }
}