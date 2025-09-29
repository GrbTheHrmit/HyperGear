// Fill out your copyright notice in the Description page of Project Settings.


#include "StateObject.h"

void StateObject::ExitState()
{
	shouldRemove = true;
	if (HasStarted())
	{
		hasStarted = false;
		CustomExitState();
		CleanupOnExit();
	}
}

void StateObject::SetupOnEnter()
{
	if (GetMaxSubstates() > 0)
	{
		substateArray = static_cast<SubStateObject**>(malloc(sizeof(SubStateObject*) * GetMaxSubstates()));
		PopulateSubstates();
	}

	InitRecordArray();
}

void StateObject::CleanupOnExit()
{
	if (substateArray)
	{
		for (int i = 0; i < GetMaxSubstates(); i++)
		{
			substateArray[i]->Exit();
			delete substateArray[i];
		}

		free(substateArray);
		substateArray = nullptr;
	}

	if (StateRecordArray)
	{
		for (int i = 0; i < maxRecords; i++)
		{
			delete StateRecordArray[i].stateData;
		}

		free(StateRecordArray);
		StateRecordArray = nullptr;
	}
}

void StateObject::SwitchCurrentState(uint8 newSubstate)
{
	if (newSubstate == currentSubstate || newSubstate < 0 || newSubstate >= GetMaxSubstates()) return;

	if (currentSubstate >= 0 && currentSubstate < GetMaxSubstates())
	{
		substateArray[currentSubstate]->Exit();
	}
	substateArray[newSubstate]->Enter();

	HandleSubstateChange(currentSubstate, newSubstate);
	currentSubstate = newSubstate;

}

void StateObject::RewindCurrentState(uint8 rewindSubstate)
{
	if (rewindSubstate == currentSubstate || rewindSubstate < 0 || rewindSubstate >= GetMaxSubstates()) return;

	if (currentSubstate >= 0 && currentSubstate < GetMaxSubstates())
	{
		substateArray[currentSubstate]->ExitRewind();
	}
	substateArray[rewindSubstate]->EnterRewind();

	HandleSubstateRewind(currentSubstate, rewindSubstate);
	currentSubstate = rewindSubstate;

}

void StateObject::InitRecordArray()
{
	if (maxRecords > 0)
	{
		StateRecordArray = static_cast<StateObjectSnapshot*>(malloc(sizeof(StateObjectSnapshot) * maxRecords));

		for (int i = 0; i < maxRecords; i++)
		{
			StateRecordArray[i] = { 0, 0, nullptr };
		}
	}
}

void StateObject::RecordCurrentState()
{
	if (!StateRecordArray) return;

	uint16 idx = (recordArrayFirst + currentRecordCount) % maxRecords;
	StateRecordArray[idx].stateMachineTime = myMachine->GetMachineTime();
	StateRecordArray[idx].activeSubstate = currentSubstate;
	GetStateData(StateRecordArray[idx].stateData);

	if (currentRecordCount < maxRecords)
	{
		currentRecordCount++;
	}
	else
	{
		recordArrayFirst = (idx + 1) % maxRecords;
	}
}

void StateObject::RewindState()
{
	if (currentRecordCount == 0) return;

	int idx = (recordArrayFirst + currentRecordCount - 1) % maxRecords;
	float cutoffTime = myMachine->GetMachineTime();
	// We must have at least 2 records to rewind 1, otherwise we dont have a remaining state to rewind to
	while (currentRecordCount >= 2 && StateRecordArray[idx].stateMachineTime > cutoffTime)
	{
		currentRecordCount--;
		idx = (recordArrayFirst + currentRecordCount - 1) % maxRecords;

		// Rewind substates just to make sure all enters and exits trigger
		RewindCurrentState(StateRecordArray[idx].activeSubstate);
	}

	// Apply the last state data we rewound to
	ApplyStateData(StateRecordArray[idx].stateData);
}
