// Fill out your copyright notice in the Description page of Project Settings.

#include "AICelebrateState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"
#include "PawnController.h"

void AICelebrateState::CustomEnterState()
{
	initialPos = myController->GetControlledPawn()->GetActorLocation();
}

StateObject* AICelebrateState::UpdateState(float dt)
{
	float dist = (myController->GetControlledPawn()->GetActorLocation() - initialPos).Length();
	if (canSwitch)
	{
		if (dist < 100)
		{
			left = !left;
			canSwitch = false;
		}
	}
	else if (dist > 300)
	{
		canSwitch = true;
	}

	myMachine->AddToValueOnBoard(ACCELINPUT, 0.5);

	if (left)
	{
		myMachine->AddToValueOnBoard(STEERINPUT, -0.3);
	}
	else
	{
		myMachine->AddToValueOnBoard(STEERINPUT, 0.3);
	}

	return this;
}

StateObject* AICelebrateState::UpdateBlockedState(float dt)
{
	return this;
}
