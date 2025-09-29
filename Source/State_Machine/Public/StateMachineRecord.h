// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "StateMachine.h"

/**
 * 
 */

struct StateObjectSnapshot
{
	float stateMachineTime;
	uint8 activeSubstate;
	void* stateData = nullptr;
};