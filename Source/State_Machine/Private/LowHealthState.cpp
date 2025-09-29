// Fill out your copyright notice in the Description page of Project Settings.


#include "LowHealthState.h"

#include "HealthState.h"

LowHealthState::LowHealthState(float max, float min) :
	HealthSubState(max, min, HealthState::HealthSubstateTypes::LOW_HEALTH_STATE)
{}

uint8 LowHealthState::Update(void* updateData)
{
	if (updateData)
	{
		float currentHP = *(static_cast<float*>(updateData));
		if (currentHP <= 0)
		{
			return HealthState::HealthSubstateTypes::DEAD_STATE;
		}

		if (currentHP > maxStateHP)
		{
			return HealthState::HealthSubstateTypes::HEALTHY_STATE;
		}
	}

	return mySubType;
}
