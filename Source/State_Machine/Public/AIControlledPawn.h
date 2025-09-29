// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AICarController.h"

#include "CoreMinimal.h"
#include "ControlledPawn.h"
#include "AIControlledPawn.generated.h"

/**
 * 
 */
UCLASS()
class STATE_MACHINE_API AAIControlledPawn : public AControlledPawn
{
	GENERATED_BODY()

public:
	AAIControlledPawn()
	{
		myController = new AICarController(this);
	}
	
};
