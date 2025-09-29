// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "PawnController.h"

#include "CoreMinimal.h"

class AAIControlledPawn;

/**
 * 
 */
class STATE_MACHINE_API AICarController : public PawnController
{
public:
	AICarController(AAIControlledPawn* controlledPawn);

	void TickController(float DeltaTime) override final;
};
