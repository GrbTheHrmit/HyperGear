// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "State_MachineWheelRear.h"
#include "State_MachineSportsWheelRear.generated.h"

/**
 *  Rear wheel definition for Sports Car.
 */
UCLASS()
class STATE_MACHINE_API UState_MachineSportsWheelRear : public UState_MachineWheelRear
{
	GENERATED_BODY()
	
public:

	UState_MachineSportsWheelRear();
};
