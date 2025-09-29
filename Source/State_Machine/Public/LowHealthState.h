// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "HealthSubState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API LowHealthState : public HealthSubState
{
public:
	LowHealthState(float max, float min);

	uint8 Update(void* updateData = nullptr);

};