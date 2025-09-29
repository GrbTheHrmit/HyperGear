// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AIBehaviorState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AISeekPlayerState : public AIBehaviorState
{
public:
	AISeekPlayerState(StateMachine* i_machine, PawnController* i_controlledPawn, APawn* i_target) :
		AIBehaviorState(i_machine, i_controlledPawn),
		myTarget(i_target)
	{}

	StateObject* UpdateState(float dt) override;
	StateObject* UpdateBlockedState(float dt) override;

private:
	APawn* myTarget = nullptr;
	int numTimesCaught = 0;
};
