// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "State_MachinePawn.h"
#include "State_MachineSportsCar.generated.h"

/**
 *  Sports car wheeled vehicle implementation
 */
UCLASS(abstract)
class STATE_MACHINE_API AState_MachineSportsCar : public AState_MachinePawn
{
	GENERATED_BODY()
	
public:

	AState_MachineSportsCar();
};
