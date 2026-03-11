// StrangerThingsRunCharacter.cpp
#include "StrangerThingsRunCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "StrangerThingsRunGameMode.h"

AStrangerThingsRunCharacter::AStrangerThingsRunCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    FurnitureMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FurnitureMesh"));
    FurnitureMesh->SetupAttachment(GetMesh());
    FurnitureMesh->SetRelativeLocation(FVector(0, 0, 80));
    GetCharacterMovement()->GravityScale = 2.0f;
    GetCharacterMovement()->JumpZVelocity = 800.0f;
    GetCharacterMovement()->MaxWalkSpeed = 600.0f;
    GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AStrangerThingsRunCharacter::OnOverlapBegin);
}

void AStrangerThingsRunCharacter::BeginPlay()
{
    Super::BeginPlay();
    TargetLaneX = 0.0f;
}

void AStrangerThingsRunCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    UpdateLanePosition(DeltaTime);
}

void AStrangerThingsRunCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AStrangerThingsRunCharacter::MoveLeft()
{
    if (PlayerState != EPlayerState::Dead && PlayerState != EPlayerState::Victory) ChangeLane(-1);
}

void AStrangerThingsRunCharacter::MoveRight()
{
    if (PlayerState != EPlayerState::Dead && PlayerState != EPlayerState::Victory) ChangeLane(1);
}

void AStrangerThingsRunCharacter::Jump()
{
    if (PlayerState == EPlayerState::Running && !GetCharacterMovement()->IsFalling())
    {
        PlayerState = EPlayerState::Jumping;
        ACharacter::Jump();
    }
}

void AStrangerThingsRunCharacter::Slide()
{
    if (PlayerState == EPlayerState::Running)
    {
        PlayerState = EPlayerState::Sliding;
        GetCapsuleComponent()->SetCapsuleHalfHeight(50.0f);
    }
}

void AStrangerThingsRunCharacter::StopSlide()
{
    if (PlayerState == EPlayerState::Sliding)
    {
        PlayerState = EPlayerState::Running;
        GetCapsuleComponent()->SetCapsuleHalfHeight(88.0f);
    }
}

void AStrangerThingsRunCharacter::ChangeLane(int32 Direction)
{
    int32 NewLane = FMath::Clamp(CurrentLane + Direction, 0, 2);
    if (NewLane != CurrentLane)
    {
        CurrentLane = NewLane;
        TargetLaneX = (CurrentLane - 1) * 200.0f;
    }
}

void AStrangerThingsRunCharacter::UpdateLanePosition(float DeltaTime)
{
    if (PlayerState == EPlayerState::Running || PlayerState == EPlayerState::Sliding)
    {
        FVector CurrentPos = GetActorLocation();
        float NewX = FMath::FInterpTo(CurrentPos.X, TargetLaneX, DeltaTime, LaneChangeSpeed);
        SetActorLocation(FVector(NewX, CurrentPos.Y, CurrentPos.Z));
    }
}

void AStrangerThingsRunCharacter::SetFurniture(EFurnitureType Type)
{
    FurnitureType = Type;
}

void AStrangerThingsRunCharacter::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor)
    {
        if (OtherActor->ActorHasTag("Obstacle"))
        {
            AStrangerThingsRunGameMode* GameMode = Cast<AStrangerThingsRunGameMode>(GetWorld()->GetAuthGameMode());
            if (GameMode) GameMode->GameOver();
        }
        else if (OtherActor->ActorHasTag("Gem"))
        {
            OtherActor->Destroy();
            AStrangerThingsRunGameMode* GameMode = Cast<AStrangerThingsRunGameMode>(GetWorld()->GetAuthGameMode());
            if (GameMode) { GameMode->CollectGem(); GameMode->AddScore(50); }
        }
    }
}
