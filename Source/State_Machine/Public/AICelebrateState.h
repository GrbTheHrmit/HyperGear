// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AIBehaviorState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AICelebrateState : public AIBehaviorState
{
public:
	AICelebrateState(StateMachine* i_machine, PawnController* i_controlledPawn) :
		AIBehaviorState(i_machine, i_controlledPawn)
	{}

	void CustomEnterState() override;
	StateObject* UpdateState(float dt) override;
	StateObject* UpdateBlockedState(float dt) override;

private:
	bool left = false;
	bool canSwitch = false;
	FVector initialPos;
};
