// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponSubState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API WeaponWinddownState : public WeaponSubState
{
public:
	WeaponWinddownState(WeaponType* i_type);

	uint8 Update(void* updateData = nullptr);

private:
	float timer = 0;

};