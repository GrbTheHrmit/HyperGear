// Fill out your copyright notice in the Description page of Project Settings.


#include "VehicleWheel.h"

FVector VehicleWheel::GetLocalImpulse(const float DeltaTime, float i_torqueToWheel, FVector localWheelVelocity)
{
	m_angularSpeed += i_torqueToWheel;

	// TODO: do something for mass and stuff that isnt hardcoded
	float roadFriction = 10.f;
	float mass = 1;
	float gravityForce = 9.8f * mass;

	FVector targetLocalVelocity(0,0,0);

	targetLocalVelocity.Z = localWheelVelocity.Z;
	targetLocalVelocity.X = (m_angularSpeed * m_dimensions.radius);

	// Account for Turn Angle
	localWheelVelocity = FQuat(FVector(0, 0, 1), -m_turnAngle) * localWheelVelocity;

	// Difference in velocity required to achieve target
	FVector localImpulse = mass * (targetLocalVelocity - localWheelVelocity);
	float aveForceMagnitude = localImpulse.Length() / DeltaTime;

	// Update slipping
	if (isSlipping)
	{
		if (aveForceMagnitude < roadFriction * m_friction.kinematicMu * gravityForce)
		{
			isSlipping = false;
		}
	}
	else
	{
		if (aveForceMagnitude > roadFriction * m_friction.staticMu * gravityForce)
		{
			isSlipping = true;
		}
	}

	float maxForce = roadFriction * m_friction.staticMu * gravityForce;
	if (isSlipping)
	{
		maxForce = roadFriction * m_friction.kinematicMu * gravityForce;
	}

	FVector appliedImpulse{ 0,0,0 };
	// Make sure we don't divide by zero to normalize
	if (aveForceMagnitude > 0.01f)
	{
		appliedImpulse = localImpulse.GetUnsafeNormal() * std::fmin(maxForce, aveForceMagnitude) * DeltaTime;

		if (std::fabs(i_torqueToWheel) < 0.01f)
		{
			m_angularSpeed -= appliedImpulse.X / m_dimensions.radius;
		}


		appliedImpulse = FQuat(FVector(0,0,1), m_turnAngle) * appliedImpulse;
	}

	return appliedImpulse;
}
