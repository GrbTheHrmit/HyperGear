// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CarController.h"

#include "CoreMinimal.h"
#include "ControlledPawn.h"
#include "StatePawn.generated.h"

UCLASS()
class STATE_MACHINE_API AStatePawn : public AControlledPawn
{
	GENERATED_BODY()

public:
	AStatePawn();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	// Input Functions
	void PressFire();
	void ReleaseFire();
	void TriggerRevive();
	
	void Accelerate(float value);
	void Steer(float value);
	void Brake(float value);

};
