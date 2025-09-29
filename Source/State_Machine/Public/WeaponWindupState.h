// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "WeaponSubState.h"

/**
 * 
 */
class STATE_MACHINE_API WeaponWindupState : public WeaponSubState
{
public:
	WeaponWindupState(WeaponType* i_type);

	uint8 Update(void* updateData = nullptr);

private:
	float timer = 0;

};
