// StrangerThingsRunCharacter.h
// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "StrangerThingsRunCharacter.generated.h"

UENUM(BlueprintType)
enum class EPlayerState : uint8
{
	Running UMETA(DisplayName = "Running"),
	Jumping UMETA(DisplayName = "Jumping"),
	Sliding UMETA(DisplayName = "Sliding"),
	Dead UMETA(DisplayName = "Dead"),
	Victory UMETA(DisplayName = "Victory")
};

UENUM(BlueprintType)
enum class EFurnitureType : uint8
{
	Chair UMETA(DisplayName = "Chair"),
	Lamp UMETA(DisplayName = "Lamp"),
	Table UMETA(DisplayName = "Table"),
	Radio UMETA(DisplayName = "Radio")
};

UCLASS()
class STRANGERTHINGSRUN_API AStrangerThingsRunCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AStrangerThingsRunCharacter();

	// Lane System
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	int32 CurrentLane = 1; // 0 = Left, 1 = Center, 2 = Right

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float LaneChangeSpeed = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float TargetLaneX = 0.0f;

	// Player State
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	EPlayerState PlayerState = EPlayerState::Running;

	// Furniture
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Furniture")
	EFurnitureType FurnitureType = EFurnitureType::Chair;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Furniture")
	UStaticMeshComponent* FurnitureMesh;

	// Animation
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* RunMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* JumpMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* SlideMontage;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Movement Functions
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void MoveLeft();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void MoveRight();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void Jump();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void Slide();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void StopSlide();

	// Lane Logic
	UFUNCTION(BlueprintCallable, Category = "Lanes")
	void ChangeLane(int32 Direction);

	// Furniture
	UFUNCTION(BlueprintCallable, Category = "Furniture")
	void SetFurniture(EFurnitureType Type);

	// Collision
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	void UpdateLanePosition(float DeltaTime);
};
