// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "SubStateObject.h"

class WeaponType;

/**
 * 
 */
class STATE_MACHINE_API WeaponSubState : public SubStateObject
{
public:
	WeaponSubState(WeaponType* i_weapon, uint8 substateType) : SubStateObject(substateType),
		myWeapon(i_weapon)
	{}

	virtual uint8 Update(void* updateData = nullptr) = 0;
	virtual void Enter() override final;

	float GetSubstateTimer() { return timer; }
	void SetCurrentTimer(float i_time) { timer = i_time; }

protected:
	WeaponType* myWeapon;
	float timer = 0;
};
