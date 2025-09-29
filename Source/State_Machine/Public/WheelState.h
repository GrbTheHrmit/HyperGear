// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "StateObject.h"
#include "VehicleWheel.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API WheelState : public StateObject
{
public:
	static enum WheelSubstateTypes : uint8
	{
		DEFAULT_STATE = 0,
		SLIPPING_STATE = 1,
		IN_AIR_STATE = 2,

		NUM_STATES // Keep this last as a helper
	};

	WheelState(StateMachine* i_machine, PawnController* i_controlledPawn, VehicleWheel* i_wheel, uint8 i_priority = DefaultStatePriorities::genericWheelPriority) :
		StateObject(i_machine, i_controlledPawn, StateTypes::WHEEL_STATE, i_priority),
		myWheel(i_wheel)
	{}

	uint8 GetMaxSubstates() override { return WheelSubstateTypes::NUM_STATES; }
	void PopulateSubstates() override;
	void HandleSubstateChange(uint8 previous, uint8 next) override final;

	virtual StateObject* UpdateState(float dt) override;
	virtual StateObject* UpdateBlockedState(float dt) override;

private:
	VehicleWheel* myWheel = nullptr;

};
