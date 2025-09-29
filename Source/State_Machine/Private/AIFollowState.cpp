// Fill out your copyright notice in the Description page of Project Settings.

#include "AIFollowState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"

StateObject* AIFollowState::UpdateState(float dt)
{
	if (followTarget)
	{
		InputStruct inputs = AIBehaviors::FollowActor(myController, followTarget, 800);
		myMachine->AddToValueOnBoard(ACCELINPUT, inputs.accel);
		myMachine->AddToValueOnBoard(BRAKEINPUT, inputs.brake);
		myMachine->AddToValueOnBoard(STEERINPUT, inputs.steering);
	}

	return this;
}

StateObject* AIFollowState::UpdateBlockedState(float dt)
{
	return this;
}
