// Copyright Epic Games, Inc. All Rights Reserved.

#include "State_MachineWheelRear.h"
#include "UObject/ConstructorHelpers.h"

UState_MachineWheelRear::UState_MachineWheelRear()
{
	AxleType = EAxleType::Rear;
	bAffectedByHandbrake = true;
	bAffectedByEngine = true;
}