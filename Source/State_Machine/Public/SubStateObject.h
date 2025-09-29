// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API SubStateObject
{
public:
	SubStateObject(uint8 substateType) :
		mySubType(substateType)
	{}
	virtual ~SubStateObject() {}
	
	// Send pointer to relevant data and update this state
	virtual uint8 Update(void* updateData = nullptr) = 0;
	

	// If something specific needs to happen on enter or exit
	virtual void Enter() {}
	virtual void Exit() {};

	// Refresh if needed for rewinding
	virtual void RefreshState() {};

	// If something specific needs to happen on enter or exit while rewinding
	virtual void EnterRewind() {};
	virtual void ExitRewind() {};

protected:
	uint8 mySubType;
};
