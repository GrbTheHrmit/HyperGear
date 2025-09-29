// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameFramework/Pawn.h"

#include "InputDefinitions.h"
#include "VehicleWheel.h"

#include "CoreMinimal.h"

class StateMachine;

/**
 * 
 */
class STATE_MACHINE_API VehicleMovementComponent
{
public:
	// Data needed to reset movement to a specific state
	struct VehicleMovementData
	{
		FQuat rotation;
		float steerAngle;
		FVector position;
		FVector velocity;
		FVector angularVelocity;
	};

	enum DriveTrainType
	{
		AWD,
		FWD,
		RWD,
		NO_DRIVE,
	};

	enum SteeringType
	{
		STANDARD,
		REAR,
		MAX_TURN,
		CRAB,
		NO_STEER,
	};

public:
	VehicleMovementComponent(APawn* i_vehiclePawn);
	~VehicleMovementComponent();

	void UpdateSteeringAngle(float steerInput, float DeltaTime);
	void UpdateForces(const float DeltaTime, InputStruct lastInput);

	void SetSteerMode(SteeringType type);
	void SetDriveMode(DriveTrainType type);

	void SetSmoothSteer(bool val) { useSmoothSteer = val; }

	float GetSpeed() { return currentSpeed; }
	void SetMaxSpeed(float value) { maxSpeed = value; }
	float GetMaxSpeed() { return maxSpeed; }
	void SetAccelStrength(float value) { accelerationStrength = value; }
	float GetAccelStrength() { return accelerationStrength; }
	float GetMaxSteer() { return maxSteeringAngle; }
	float GetBrakeStrength() { return brakeStrength; }

	void GetCurrentMovementData(VehicleMovementData& o_data);
	void ApplyMovementData(VehicleMovementData& i_data);

private:
	APawn* vehiclePawn = nullptr;
	UPrimitiveComponent* physicsComponent = nullptr;
	TArray<VehicleWheel*> wheelArray;
	//
	sWheelSpacing m_wheelSpacing;

	// Car Settings
	float maxSpeed = 1000;
	float accelerationStrength = 500;
	float brakeStrength = 1500;
	float engineBrakeTorque = 200;
	float maxSteeringAngle = 3.14f / 6.f; // In Radians
	float currentSteeringAngle = 0;

	// Used for smooth steer logic (Degrees per Second)
	float steerSpeed = 0.5f;

	int numWheels;

	// Whether or not wheels "snap" to rotation value
	bool useSmoothSteer = true;
	bool useTractionControl = false;

	float currentSpeed = 0;
};

