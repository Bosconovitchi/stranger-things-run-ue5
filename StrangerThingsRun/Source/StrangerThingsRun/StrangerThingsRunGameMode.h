// StrangerThingsRunGameMode.h
// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StrangerThingsRunGameMode.generated.h"

UCLASS()
class STRANGERTHINGSRUN_API AStrangerThingsRunGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AStrangerThingsRunGameMode();

	// Game State
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 CurrentScore = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 CollectedGems = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float DistanceTraveled = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	bool bIsGameOver = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	bool bHasWon = false;

	// Furniture selection (0-3)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 SelectedFurniture = 0;

	// Game Settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float GameSpeed = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float MaxGameSpeed = 1500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	float VictoryDistance = 2000.0f;

	// Lane System (3 lanes)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lanes")
	float LaneWidth = 200.0f;

	UFUNCTION(BlueprintCallable, Category = "Game")
	void AddScore(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void CollectGem();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void GameOver();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void Victory();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void ResetGame();

protected:
	virtual void BeginPlay() override;
};
