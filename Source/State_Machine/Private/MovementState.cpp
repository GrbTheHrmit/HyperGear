// Fill out your copyright notice in the Description page of Project Settings.


#include "MovementState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"

StateObject* MovementState::UpdateState(float dt)
{

	// Update Wheels

	InputStruct inputs;
	myMachine->GetValueFromBoard(ACCELINPUT, inputs.accel);
	myMachine->GetValueFromBoard(BRAKEINPUT, inputs.brake);
	myMachine->GetValueFromBoard(STEERINPUT, inputs.steering);

	myMovement->UpdateForces(dt, inputs);


	recordTimer += dt;
	if (recordTimer > recordFrequency)
	{
		RecordCurrentState();
		recordTimer = 0;
	}

	return this;
}

StateObject* MovementState::UpdateBlockedState(float dt)
{
	// Need to still record for rewind movement
	recordTimer += dt;
	if (recordTimer > recordFrequency)
	{
		RecordCurrentState();
		recordTimer = 0;
	}

	//TODO Do something to stop movement

	return this;
}

void MovementState::GetStateData(void*& o_stateData)
{
	// Instantiate new struct if needed
	if (o_stateData == nullptr)
	{
		o_stateData = new MovementStateData();
	}

	MovementStateData* movementData = static_cast<MovementStateData*>(o_stateData);
	
	myMovement->GetCurrentMovementData(movementData->movementData);

	InputStruct inputs;
	myMachine->GetValueFromBoard(ACCELINPUT, inputs.accel);
	myMachine->GetValueFromBoard(BRAKEINPUT, inputs.brake);
	myMachine->GetValueFromBoard(STEERINPUT, inputs.steering);
	movementData->inputs = inputs;
}

void MovementState::ApplyStateData(void* i_stateData)
{
	if (i_stateData == nullptr) return;

	MovementStateData* movementData = static_cast<MovementStateData*>(i_stateData);

	myMovement->ApplyMovementData(movementData->movementData);

	myMachine->PutValueOnBoard(ACCELINPUT, movementData->inputs.accel);
	myMachine->PutValueOnBoard(BRAKEINPUT, movementData->inputs.brake);
	myMachine->PutValueOnBoard(STEERINPUT, movementData->inputs.steering);
}
