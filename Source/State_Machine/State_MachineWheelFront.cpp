// Copyright Epic Games, Inc. All Rights Reserved.

#include "State_MachineWheelFront.h"
#include "UObject/ConstructorHelpers.h"

UState_MachineWheelFront::UState_MachineWheelFront()
{
	AxleType = EAxleType::Front;
	bAffectedBySteering = true;
	MaxSteerAngle = 40.f;
}