// Fill out your copyright notice in the Description page of Project Settings.


#include "AISeekPlayerState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"

#include "AIWaitState.h"
#include "AICelebrateState.h"

StateObject* AISeekPlayerState::UpdateState(float dt)
{
	float distToTarget = (myController->GetControlledPawn()->GetActorLocation() - myTarget->GetActorLocation()).Length();
	if (distToTarget < 100)
	{
		numTimesCaught++;
		if (numTimesCaught >= 3)
		{
			// Create a blocking wait state for 1 second before celebrating
			// Manually add it since we are also making a celebrate state
			AIWaitState* waitState = new AIWaitState(myMachine, myController, 1);
			myMachine->AddState(waitState);

			ExitState();
			AICelebrateState* newState = new AICelebrateState(myMachine, myController);
			return newState;
		}
		else
		{
			// Create a blocking wait state for 3 seconds if we reach the target
			AIWaitState* waitState = new AIWaitState(myMachine, myController, 3);
			return waitState;
		}
	}

	if (myTarget)
	{
		InputStruct inputs = AIBehaviors::SeekActor(myController, myTarget);
		myMachine->AddToValueOnBoard(ACCELINPUT, inputs.accel);
		myMachine->AddToValueOnBoard(BRAKEINPUT, inputs.brake);
		myMachine->AddToValueOnBoard(STEERINPUT, inputs.steering);
	}

	return this;
}

StateObject* AISeekPlayerState::UpdateBlockedState(float dt)
{
	return this;
}
