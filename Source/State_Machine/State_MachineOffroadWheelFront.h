// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "State_MachineWheelFront.h"
#include "State_MachineOffroadWheelFront.generated.h"

/**
 *  Front wheel definition for Offroad Car.
 */
UCLASS()
class STATE_MACHINE_API UState_MachineOffroadWheelFront : public UState_MachineWheelFront
{
	GENERATED_BODY()
	
public:
	UState_MachineOffroadWheelFront();
};
