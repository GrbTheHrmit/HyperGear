// Fill out your copyright notice in the Description page of Project Settings.


#include "WheelState.h"

void WheelState::PopulateSubstates()
{
	if (substateArray != nullptr)
	{
		// TODO Populate
		/*substateArray[HealthSubstateTypes::HEALTHY_STATE] = new HealthyState(maxHP, maxHP * 0.25f);
		substateArray[HealthSubstateTypes::LOW_HEALTH_STATE] = new LowHealthState(maxHP * 0.33f, 0);
		substateArray[HealthSubstateTypes::DEAD_STATE] = new DeadState(0, 0, myController);

		SwitchCurrentState(HealthSubstateTypes::HEALTHY_STATE);*/
	}
}

void WheelState::HandleSubstateChange(uint8 previous, uint8 next)
{}

StateObject* WheelState::UpdateState(float dt)
{
	// TODO Update wheel contacts and stuff


	return this;
}

StateObject* WheelState::UpdateBlockedState(float dt)
{
	return this;
}

