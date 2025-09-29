// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine.h" 

#include "BlackboardVariableNames.h"

StateMachine::StateMachine() :
	stateQueue(new std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>()),
	backupQueue(new std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>())
{}

StateMachine::~StateMachine()
{
	if (stateQueue != nullptr)
	{
		while (!stateQueue->empty())
		{
			StateObject* state = stateQueue->top();
			stateQueue->pop();
			delete state;
		}
		delete stateQueue;
	}
	
	if (backupQueue != nullptr)
	{
		while (!backupQueue->empty())
		{
			StateObject* state = backupQueue->top();
			backupQueue->pop();
			delete state;
		}
		delete backupQueue;
	}

}

void StateMachine::ProcessInput(InputStruct i_struct)
{
	PutValueOnBoard(ACCELERATIONINPUT, i_struct.accel);
	PutValueOnBoard(BRAKEINPUT, i_struct.brake);
	PutValueOnBoard(STEERINPUT, i_struct.steering);
}

void StateMachine::Update(float dt)
{
	effectiveMachineTime += dt;

	// Bitmaps for tracking which states we are not allowing
	uint16 blocked = 0x00;
	uint16 toRemove = 0x00;
	
	uint16 tempActiveStatesMap = 0x00;
	uint16 tempExistingStatesMap = 0x00;

	while (!stateQueue->empty())
	{
		StateObject* state = stateQueue->top();
		stateQueue->pop();

		// Do not place this state back in the list
		if (toRemove & GetStateBitMap(state->GetType()))
		{
			// If we are forcibly ending this state, exit and cleanup the memory
			state->ExitState();
			delete state;
			continue;
		}


		// Skip processing this state if its function is blocked
		if (blocked & GetStateBitMap(state->GetType()))
		{
			// This should never return a new state, only itself or nullptr
			StateObject* newState = state->UpdateBlockedState(dt);

			if (newState != nullptr)
			{
				// Add to list of existing states for next frame if we haven't removed the state
				tempExistingStatesMap = tempExistingStatesMap | GetStateBitMap(newState->GetType());
				backupQueue->emplace(newState);

				// If we have returned a new state we need to check if the old one is still valid
				if (newState != state)
				{
					// Add the new state to the currently used existing state map so we dont create duplicates of these on this frame (now that we know its different than the old one)
					existingStatesMap = existingStatesMap | GetStateBitMap(newState->GetType());

					// Check if the old state has ended
					if (state->ShouldRemove())
					{
						delete state;
					}
					else // NOTE: This else is adding the old state because we already added the new one earlier after the nullptr check
					{

						// Add any newly created states to the stateMap.
						// This might mean that we get a blocked or removed state in the map for one frame but this should only be used by states
						// to check if they should create new versions of a state for duplicates
						tempExistingStatesMap = tempExistingStatesMap | GetStateBitMap(state->GetType());
						backupQueue->emplace(state);
					}
				}
			}
			else
			{
				delete state;
			}
			continue;
		}
		
		// Enter state if we haven't processed it yet
		if (!state->HasStarted())
		{
			state->EnterState();
		}

		uint16 stateBlockMap = state->GetBlockMap();
		uint16 stateRemoveMap = state->GetRemoveMap();

		// Add to active state map if we process this state
		tempActiveStatesMap = tempActiveStatesMap | GetStateBitMap(state->GetType());
		// Update this state
		StateObject* newState = state->UpdateState(dt);
		

		// Place the resulting state in the next queue. (Will be the same state if unchanged)
		if (newState != nullptr)
		{
			// Add to list of existing states for next frame
			tempExistingStatesMap = tempExistingStatesMap | GetStateBitMap(newState->GetType());
			backupQueue->emplace(newState);

			// If we have returned a new state we need to check if the old one is still valid
			if (newState != state)
			{
				// Add the new state to the currently used existing state map so we dont create duplicates of these on this frame (now that we know its different than the old one)
				existingStatesMap = existingStatesMap | GetStateBitMap(newState->GetType());

				// Check if the old state has ended
				if (state->ShouldRemove())
				{
					delete state;
				}
				else // NOTE: This else is adding the old state because we already added the new one earlier after the nullptr check
				{

					// Add any newly created states to the stateMap.
					// This might mean that we get a blocked or removed state in the map for one frame but this should only be used by states
					// to check if they should create new versions of a state for duplicates
					tempExistingStatesMap = tempExistingStatesMap | GetStateBitMap(state->GetType());
					backupQueue->emplace(state);
				}
			}
		}
		else // If NewState is nullptr we assume thats a sign the state has removed itself
		{
			delete state;
		}

		// Add the states the processed state blocks and removes to our bit maps
		blocked = blocked | stateBlockMap;
		toRemove = toRemove | stateRemoveMap;
	}

	// Swap state queue and backup queue. State queue should always be empty here
	std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>* temp = stateQueue;
	stateQueue = backupQueue;
	backupQueue = temp;

	activeStatesMap = tempActiveStatesMap;
	existingStatesMap = tempExistingStatesMap;
}

void StateMachine::UpdateRewind(float dt)
{
	effectiveMachineTime -= dt;

	while (!stateQueue->empty())
	{
		StateObject* state = stateQueue->top();
		stateQueue->pop();

		state->RewindState();
		backupQueue->emplace(state);
	}

	// Swap state queue and backup queue. State queue should always be empty here
	std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>* temp = stateQueue;
	stateQueue = backupQueue;
	backupQueue = temp;
}

void StateMachine::InitStates()
{
	while (!stateQueue->empty())
	{
		StateObject* state = stateQueue->top();
		stateQueue->pop();

		state->EnterState();
		backupQueue->emplace(state);
	}

	// Swap state queue and backup queue. State queue should always be empty here
	std::priority_queue<StateObject*, std::vector<StateObject*>, StateComparer>* temp = stateQueue;
	stateQueue = backupQueue;
	backupQueue = temp;
}

void StateMachine::AddState(StateObject* state)
{
	// Dont want to add states to the actively processing list
	backupQueue->emplace(state);
}

void StateMachine::CleanupStates()
{
	while (!stateQueue->empty())
	{
		StateObject* state = stateQueue->top();
		stateQueue->pop();

		state->CleanupOnExit();

		delete state;
	}

	while (!backupQueue->empty())
	{
		StateObject* state = backupQueue->top();
		backupQueue->pop();

		state->CleanupOnExit();

		delete state;
	}
}

void StateMachine::PutValueOnBoard(const std::string string, float value)
{
	if (myBlackboard.contains(string))
	{
		myBlackboard.at(string) = value;
	}
	else
	{
		myBlackboard.emplace(string, value);
	}
}

bool StateMachine::GetValueFromBoard(const std::string string, float& o_value)
{
	if (myBlackboard.contains(string))
	{
		o_value = myBlackboard.at(string);
		return true;
	}
	
	return false;
}

bool StateMachine::RemoveValueFromBoard(const std::string string, float& o_value)
{
	if (myBlackboard.contains(string))
	{
		o_value = myBlackboard.at(string);
		myBlackboard.erase(string);
		return true;
	}

	return false;
}

void StateMachine::AddToValueOnBoard(const std::string string, float value)
{
	if (myBlackboard.contains(string))
	{
		myBlackboard.at(string) += value;
	}
	else
	{
		myBlackboard.emplace(string, value);
	}
}

void StateMachine::AddToValueOnBoard(const std::string string, float value, float& o_value)
{
	if (myBlackboard.contains(string))
	{
		myBlackboard.at(string) += value;
	}
	else
	{
		myBlackboard.emplace(string, value);
		
	}

	o_value = myBlackboard.at(string);
}
