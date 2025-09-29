// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AIBehaviorState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AIAvoidState : public AIBehaviorState
{
public:
	AIAvoidState(StateMachine* i_machine, PawnController* i_controlledPawn, AActor* i_avoidActor) :
		AIBehaviorState(i_machine, i_controlledPawn, DefaultStatePriorities::genericInputPriority),
		avoidActor(i_avoidActor)
	{}

	StateObject* Update(float dt);
	StateObject* UpdateBlocked(float dt);

private:
	AActor* avoidActor = nullptr;
};
