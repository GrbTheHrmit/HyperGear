// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "StateObject.h"
#include "VehicleMovementComponent.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API MovementState : public StateObject
{
public:
	struct MovementStateData
	{
		VehicleMovementComponent::VehicleMovementData movementData;
		InputStruct inputs;
	};

	/*static enum MovementSubstateTypes : uint8
	{
		DEFAULT_STATE = 0,
		//DRIFTING_STATE = 1,
		//SLIDING_STATE = 2,
		//GRIPPY_STATE = 3,

		NUM_STATES // Keep this last as a helper
	};*/

	MovementState(StateMachine* i_machine, PawnController* i_controlledPawn, VehicleMovementComponent* i_movement, uint8 i_priority = DefaultStatePriorities::genericMovementPriority) :
		StateObject(i_machine, i_controlledPawn, StateTypes::MOVEMENT_STATE, i_priority),
		myMovement(i_movement)
	{}

	uint8 GetMaxSubstates() override { return 0; }
	void PopulateSubstates() override {}
	void HandleSubstateChange(uint8 previous, uint8 next) override final {}
	void HandleSubstateRewind(uint8 current, uint8 rewind) override final {}

	virtual StateObject* UpdateState(float dt) override;
	virtual StateObject* UpdateBlockedState(float dt) override;

	void GetStateData(void*& o_stateData) override final;
	void ApplyStateData(void* i_stateData) override final;

protected:
	VehicleMovementComponent* myMovement = nullptr;

	// Make sure this is enough combined with max records to have full rewind time
	float recordFrequency = 0.15f;
	float recordTimer = 0;

};