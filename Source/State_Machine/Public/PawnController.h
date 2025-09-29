// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ControlledPawn.h"

#include "InputDefinitions.h"
#include "DamageInterfaces.h"

#include "StateMachine.h"
#include "VehicleMovementComponent.h"

#include "WeaponType.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API PawnController : public IHittable
{
public:
	PawnController(AControlledPawn* controlledPawn);
	virtual void TickController(float DeltaTime);

	// Aim Helpers
	FVector GetAimDirection() { return myPawn->GetActorForwardVector(); }
	AActor* GetTargetActor() { return nullptr; }

	AControlledPawn* GetControlledPawn() { return myPawn; }
	VehicleMovementComponent* GetVehicleMovement() { return &myVehicleMovement; }

	void Explode() { myPawn->Explode(); }
	void UnExplode() { myPawn->UnExplode(); }
	void SetOverheatPercent(float percent) { myPawn->SetOverheatPercent(percent); }


	void ProcessNewInput(InputStruct i_input);

	void AddWeapon(WeaponType* type);
	void FireWeapon(int idx);
	void ReleaseFireWeapon(int idx);

	void Revive();
	void StartRewind();
	void EndRewind();

public:
	// Hittable Implementation
	virtual void ApplyHit(HitInfo hitInfo) override;

protected:
	StateMachine myStateMachine;
	VehicleMovementComponent myVehicleMovement;
	AControlledPawn* myPawn = nullptr;

private:
	TArray<WeaponType*> myWeapons;
	InputStruct lastInput;

	float minRewindTime = 1;
	float maxRewindTime = 3;
	float rewindTimer = 0;
	float rewindCD = 0;
	float rewindFactor = 3;
	bool activatedRewind = false;
};
