// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "State_MachineWheelRear.h"
#include "State_MachineOffroadWheelRear.generated.h"

/**
 *  Rear wheel definition for Offroad Car.
 */
UCLASS()
class STATE_MACHINE_API UState_MachineOffroadWheelRear : public UState_MachineWheelRear
{
	GENERATED_BODY()
	
public:

	UState_MachineOffroadWheelRear();
};
