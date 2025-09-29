// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "StateObject.h"
#include "AIBehaviors.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AIBehaviorState : public StateObject
{
public:
	AIBehaviorState(StateMachine* i_machine, PawnController* i_controlledPawn, uint8 i_priority = DefaultStatePriorities::genericInputPriority) :
		StateObject(i_machine, i_controlledPawn, StateTypes::INPUT_STATE, i_priority)
	{
		// Make sure this isnt rewindable
		maxRecords = 0;
	}

	// This type of StateObject does not have subtypes
	uint8 GetMaxSubstates() override final { return 0; }
	void PopulateSubstates() override final {};
	void HandleSubstateChange(uint8 previous, uint8 next) override final {};
	void HandleSubstateRewind(uint8 current, uint8 rewind) override final {};

	void GetStateData(void*& o_stateData) override final {}
	void ApplyStateData(void* i_stateData) override final {}
};
