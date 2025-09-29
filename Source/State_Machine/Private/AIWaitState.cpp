// Fill out your copyright notice in the Description page of Project Settings.

#include "AIWaitState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"

StateObject* AIWaitState::UpdateState(float dt)
{
	timer += dt;

	if (timer > duration)
	{
		// remove the wait to stop blocking other inputs
		ExitState();
		return nullptr;
	}

	// Full brake while waiting
	myMachine->AddToValueOnBoard(BRAKEINPUT, 1);

	return this;
}

StateObject* AIWaitState::UpdateBlockedState(float dt)
{
	// Blocking does not stop timer ticking
	timer += dt;

	return this;
}
