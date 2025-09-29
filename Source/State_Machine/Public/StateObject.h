// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "StateTypes.h"
#include "SubStateObject.h"

#include "StateMachineRecord.h"

class PawnController;
class StateMachine;

class STATE_MACHINE_API StateObject
{
public:
	StateObject(StateMachine* i_machine, PawnController* i_controlledPawn, StateTypes i_state = StateTypes::NUM_STATES, uint8 i_priority = 255) :
		myMachine(i_machine), myController(i_controlledPawn),
		// Initialize our bitmaps to block any invalid states
		blockMap(0xFF << StateTypes::NUM_STATES),
		removeMap(0xFF << StateTypes::NUM_STATES),
		priority(i_priority),
		stateType(i_state),
		recordArrayFirst(maxRecords - 1) // Doing this to setup the array indices (if maxrecords is 0 this shouldnt matter)
	{}

	virtual ~StateObject() {}


	// State Getters
	//---------------
	uint8 GetPriority() const { return priority; }
	uint16 GetBlockMap() const { return blockMap; }
	uint16 GetRemoveMap() const { return removeMap; }
	StateTypes GetType() const { return stateType; }

	// Bitmap Setters
	// --------------
	void AddStateToBlockMap(StateTypes type) { blockMap = blockMap | GetStateBitMap(type); }
	void RemoveStateFromBlockMap(StateTypes type) { blockMap = blockMap & ~(GetStateBitMap(type)); }
	void ClearBlockMap() { blockMap = 0xFF << StateTypes::NUM_STATES; }
	void BlockAll() { blockMap = 0xFF & ~(GetStateBitMap(stateType)); }

	void AddStateToRemoveMap(StateTypes type) { removeMap = removeMap | GetStateBitMap(type); }
	void RemoveStateFromRemoveMap(StateTypes type) { removeMap = removeMap & ~(GetStateBitMap(type)); }
	void ClearRemoveMap() { removeMap = 0xFF << StateTypes::NUM_STATES; }
	void RemoveAll() { removeMap = 0xFF & ~(GetStateBitMap(stateType)); }


	void EnterState() 
	{ 
		hasStarted = true;
		SetupOnEnter();
		CustomEnterState();
		// Record initial state
		RecordCurrentState();
	}

	// Please remember to set shouldRemove if you override this
	void ExitState();

	void SetupOnEnter();

	void CleanupOnExit();

	void SwitchCurrentState(uint8 newSubstate);
	void RewindCurrentState(uint8 rewindSubstate);

	// Deals with rewinds
	// ------------------
	void InitRecordArray();

	void RecordCurrentState();
	void RewindState();

	// Virtual Functions to implement
	// ------------------------------

	virtual uint8 GetMaxSubstates() = 0;
	virtual void PopulateSubstates() = 0;

	// For handling any custom logic on state changes
	virtual void HandleSubstateChange(uint8 previous, uint8 next) = 0;
	virtual void HandleSubstateRewind(uint8 current, uint8 rewind) = 0;
	
	// This is called right AFTER populating subarray
	virtual void CustomEnterState() {};
	// This is called right BEFORE destroying subarray
	virtual void CustomExitState() {};

	// Update functions return pointers to the resulting state. Self if nothing has changed, nullptr if this state has finished
	virtual StateObject* UpdateState(float dt) = 0;
	virtual StateObject* UpdateBlockedState(float dt) = 0;

	virtual void GetStateData(void*& o_stateData) = 0;
	virtual void ApplyStateData(void* i_stateData) = 0;

	// Equality operators for comparing
	// --------------------------------
	bool operator!=(const StateObject& other) const
	{
		return priority != other.GetPriority();
	}

	bool operator<(const StateObject& other) const
	{
		return priority < other.GetPriority();
	}

	bool ShouldRemove() { return shouldRemove; }
	bool HasStarted() { return hasStarted; }

protected:
	StateObjectSnapshot* StateRecordArray = nullptr;

	StateMachine* myMachine = nullptr;
	PawnController* myController = nullptr;
	bool shouldRemove = false;
	bool hasStarted = false;

	uint8 priority;
	StateTypes stateType = StateTypes::NUM_STATES;

	// Sub classes of this state object should instantiate these
	uint8 currentSubstate = 255;
	SubStateObject** substateArray = nullptr;

	uint16 blockMap;
	uint16 removeMap;
	
	uint16 maxRecords = 64;
	uint16 recordArrayFirst = 0;
	uint16 currentRecordCount = 0;
};

// Class for comparing 2 stateobject pointers in a priority queue
class StateComparer {
public:
	bool operator()(StateObject* a, StateObject* b) const
	{
		return a->GetPriority() > b->GetPriority();
	}
};
