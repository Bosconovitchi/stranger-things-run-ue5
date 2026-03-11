#include "StrangerThingsRunGameMode.h"
#include "StrangerThingsRunCharacter.h"

AStrangerThingsRunGameMode::AStrangerThingsRunGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AStrangerThingsRunGameMode::BeginPlay()
{
    Super::BeginPlay();
}

void AStrangerThingsRunGameMode::AddScore(int32 Amount)
{
    CurrentScore += Amount;
}

void AStrangerThingsRunGameMode::CollectGem()
{
    CollectedGems++;
}

void AStrangerThingsRunGameMode::GameOver()
{
    bIsGameOver = true;
    PlayerState = EPlayerState::Dead;
}

void AStrangerThingsRunGameMode::Victory()
{
    bHasWon = true;
    PlayerState = EPlayerState::Victory;
}

void AStrangerThingsRunGameMode::ResetGame()
{
    CurrentScore = 0;
    CollectedGems = 0;
    DistanceTraveled = 0.0f;
    bIsGameOver = false;
    bHasWon = false;
    GameSpeed = 500.0f;
}
