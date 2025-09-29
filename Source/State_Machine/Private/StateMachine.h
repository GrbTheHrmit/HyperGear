// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "PawnController.h"

#include "StateObject.h"
#include "InputDefinitions.h"

#include <queue>
#include <unordered_map>
#include <string>


class STATE_MACHINE_API StateMachine
{
public:
	StateMachine();

	~StateMachine();

	void ProcessInput(InputStruct i_struct);
	void Update(float dt);
	void UpdateRewind(float dt);
	
	// This should only be done once after adding all long term states to the machine
	void InitStates();
	void AddState(StateObject* state);
	void CleanupStates();

	bool HasActiveState(StateTypes type) { return activeStatesMap & GetStateBitMap(type); }
	// Use this to check before creating duplicate states if needed
	bool HasState(StateTypes type) { return existingStatesMap & GetStateBitMap(type); }

	StateObject* GetHighestPriorityState() { return stateQueue->top(); }
	float getNumStates() { return stateQueue->size(); }

	// Put or replace existing value on board under this string name
	void PutValueOnBoard(const std::string string, float value);
	// Add this value to the current one under this string name, This will create a new value if one doesnt exist
	void AddToValueOnBoard(const std::string string, float value);
	// Add this value to the current one under this string name, This will create a new value if one doesnt exist, returns resulting value
	void AddToValueOnBoard(const std::string string, float value, float& o_value);
	bool GetValueFromBoard(const std::string string, float& o_value);
	bool RemoveValueFromBoard(const std::string string, float& o_value);

	float GetMachineTime() { return effectiveMachineTime; }

private:

	std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>* stateQueue = nullptr;
	std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>* backupQueue = nullptr;

	std::unordered_map<std::string, float> myBlackboard;

	

	float effectiveMachineTime = 0;

	// This is a bitmask for the processed Active states as of last frame
	uint16 activeStatesMap = 0x00;

	// This is a bitmask for ALL of the states we currently have in the queue
	// This INCLUDES blocked states and states added on this frame
	// This will also include deleted states until the end of the frame
	uint16 existingStatesMap = 0x00;
};
