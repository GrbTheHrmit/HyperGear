// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "SubStateObject.h"

/**
 * 
 */
class STATE_MACHINE_API HealthSubState : public SubStateObject
{
public:
	HealthSubState(float max, float min, uint8 substateType) : SubStateObject(substateType),
		maxStateHP(max), minStateHP(min)
	{}

	virtual uint8 Update(void* updateData = nullptr) = 0;

protected:
	float maxStateHP;
	float minStateHP;
};
