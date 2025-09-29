// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "VehicleDefinitions.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API VehicleWheel
{
public:
	VehicleWheel(FVector i_offset, sFrictionValues i_friction, sWheelDimensions i_dims) :
		localOffset(i_offset), m_friction(i_friction), m_dimensions(i_dims)
	{}

	FVector GetLocalImpulse(const float DeltaTime, float i_torqueToWheel, FVector localWheelVelocity);

	// Invert reverses steer direction for this wheel, Useful for crab walk behaviors
	void SetWheelSteer(bool i_canSteer, bool invert = false)
	{
		if (i_canSteer)
		{
			wheelSteer = invert ? -1 : 1;
		}
		else
		{
			wheelSteer = 0;
		}
	}
	void SetWheelSpear(int i_steer) { wheelSteer = i_steer; }
	// Invert reverses drive direction for this wheel, Useful for tank behaviors and quick turns
	void SetWheelDrive(bool i_hasDrive, bool invert = false)
	{
		if (i_hasDrive)
		{
			wheelDrive = invert ? -1 : 1;
		}
		else
		{
			wheelDrive = 0;
		}
	}
	void SetWheelDrive(int i_drive) { wheelDrive = i_drive; }
	int GetWheelSteer() { return wheelSteer; }
	int GetWheelDrive() { return wheelDrive; }

	void SetTurnAngle(float i_rads) { m_turnAngle = i_rads; }
	void SetWheelSpeed(float groundSpeed) { m_angularSpeed = groundSpeed / m_dimensions.radius; }
	float GetWheelSpeed() { return m_angularSpeed * m_dimensions.radius; }
	float GetTurnAngle() { return m_turnAngle; }

	bool Slipping() { return isSlipping; }
	void SetRestLocalOffset(FVector i_offset) { localOffset = i_offset; }
	FVector GetRestLocalOffset() { return localOffset; }
	float GetRadius() { return m_dimensions.radius; }

protected:
	FVector localOffset;
	sWheelDimensions m_dimensions;
	sFrictionValues m_friction;

	float m_turnAngle = 0;
	float m_angularSpeed = 0;

	int wheelSteer = 1;
	int wheelDrive = 1;

	bool isSlipping = false;


};
