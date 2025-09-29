// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AIBehaviorState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AIArriveLocationState : public AIBehaviorState
{
public:
	AIArriveLocationState(StateMachine* i_machine, PawnController* i_controlledPawn, FVector i_targetLocation) :
		AIBehaviorState(i_machine, i_controlledPawn, DefaultStatePriorities::genericInputPriority),
		targetLocation(i_targetLocation)
	{}

	StateObject* Update(float dt);
	StateObject* UpdateBlocked(float dt);

private:
	FVector targetLocation;
};
