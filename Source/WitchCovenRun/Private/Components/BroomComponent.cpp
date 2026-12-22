#include "Components/BroomComponent.h"
#include "PaperFlipbookComponent.h"
#include "NiagaraComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

UBroomComponent::UBroomComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    // Create broom flipbook component
    BroomFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("BroomFlipbook"));
    BroomFlipbook->SetupAttachment(GetOwner()->GetRootComponent());
    BroomFlipbook->SetRelativeLocation(FVector(0.0f, 0.0f, -20.0f));
    BroomFlipbook->SetCollisionProfileName(TEXT("NoCollision"));

    // Default broom styles data
    BroomStyles.SetNum(5);

    // Default Broom (Index 0)
    BroomStyles[0].Style = EBroomStyle::Default;
    BroomStyles[0].TrailColor = FLinearColor(0.6f, 0.4f, 0.2f, 1.0f); // Brown

    // Swift Broom (Index 1)
    BroomStyles[1].Style = EBroomStyle::Swift;
    BroomStyles[1].TrailColor = FLinearColor(0.2f, 0.8f, 1.0f, 1.0f); // Cyan

    // Golden Broom (Index 2)
    BroomStyles[2].Style = EBroomStyle::Golden;
    BroomStyles[2].TrailColor = FLinearColor(1.0f, 0.85f, 0.0f, 1.0f); // Gold

    // Phantom Broom (Index 3)
    BroomStyles[3].Style = EBroomStyle::Phantom;
    BroomStyles[3].TrailColor = FLinearColor(0.5f, 0.2f, 0.8f, 0.8f); // Purple transparent

    // Starfall Broom (Index 4)
    BroomStyles[4].Style = EBroomStyle::Starfall;
    BroomStyles[4].TrailColor = FLinearColor(1.0f, 0.5f, 1.0f, 1.0f); // Pink
}

void UBroomComponent::BeginPlay()
{
    Super::BeginPlay();

    // Initialize with default broom
    SetBroomStyle(0);
}

void UBroomComponent::SetBroomStyle(int32 StyleIndex)
{
    StyleIndex = FMath::Clamp(StyleIndex, 0, BroomStyles.Num() - 1);
    CurrentStyle = BroomStyles[StyleIndex].Style;

    if (BroomFlipbook && BroomStyles[StyleIndex].FlyFlipbook)
    {
        BroomFlipbook->SetFlipbook(BroomStyles[StyleIndex].FlyFlipbook);
    }

    // Update trail color if dash effect is active
    if (DashTrailEffect)
    {
        DashTrailEffect->SetVariableLinearColor(TEXT("TrailColor"), BroomStyles[StyleIndex].TrailColor);
    }
}

FBroomData UBroomComponent::GetCurrentBroomData() const
{
    if (BroomStyles.IsValidIndex((int32)CurrentStyle))
    {
        return BroomStyles[(int32)CurrentStyle];
    }
    return FBroomData();
}

void UBroomComponent::ActivateDashEffect()
{
    if (DashTrailEffect)
    {
        DashTrailEffect->Activate(true);
    }

    // Play dash sound
    if (BroomAudio && BroomStyles[(int32)CurrentStyle].FlySound)
    {
        BroomAudio->SetSound(BroomStyles[(int32)CurrentStyle].FlySound->Sound);
        BroomAudio->Play();
    }
}

void UBroomComponent::DeactivateDashEffect()
{
    if (DashTrailEffect)
    {
        DashTrailEffect->Deactivate();
    }
}

void UBroomComponent::SetFlySpeed(float Speed)
{
    // Adjust flipbook play rate based on speed
    if (BroomFlipbook)
    {
        float PlayRate = FMath::Clamp(Speed / 800.0f, 0.5f, 2.0f);
        BroomFlipbook->SetPlayRate(PlayRate);
    }
}