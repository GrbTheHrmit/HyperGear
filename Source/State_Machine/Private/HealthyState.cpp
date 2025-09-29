// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthyState.h"

#include "HealthState.h"

HealthyState::HealthyState(float max, float min) : 
	HealthSubState(max, min, HealthState::HealthSubstateTypes::HEALTHY_STATE)
{}

uint8 HealthyState::Update(void* updateData)
{
	if (updateData)
	{
		float currentHP = *(static_cast<float*>(updateData));
		if (currentHP <= 0)
		{
			return HealthState::HealthSubstateTypes::DEAD_STATE;
		}

		if (currentHP < minStateHP)
		{
			return HealthState::HealthSubstateTypes::LOW_HEALTH_STATE;
		}
	}

	return mySubType;
}
