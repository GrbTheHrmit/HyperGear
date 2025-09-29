// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AIBehaviorState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AIWaitState : public AIBehaviorState
{
public:
	AIWaitState(StateMachine* i_machine, PawnController* i_controlledPawn, float i_duration) :
		AIBehaviorState(i_machine, i_controlledPawn, DefaultStatePriorities::topInputPriority),
		duration(i_duration)
	{
		AddStateToBlockMap(INPUT_STATE);
	}

	StateObject* UpdateState(float dt) override;
	StateObject* UpdateBlockedState(float dt) override;

private:
	float duration;
	float timer = 0;
};
