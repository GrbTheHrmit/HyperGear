// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "State_MachineWheelFront.h"
#include "State_MachineSportsWheelFront.generated.h"

/**
 *  Front wheel definition for Sports Car.
 */
UCLASS()
class STATE_MACHINE_API UState_MachineSportsWheelFront : public UState_MachineWheelFront
{
	GENERATED_BODY()
	
public:

	UState_MachineSportsWheelFront();
};
