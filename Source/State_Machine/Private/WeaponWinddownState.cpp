// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponWinddownState.h"

#include "WeaponState.h"

WeaponWinddownState::WeaponWinddownState(WeaponType* i_type) :
	WeaponSubState(i_type, WeaponState::WeaponSubstateTypes::WINDUP_STATE)
{}

uint8 WeaponWinddownState::Update(void* updateData)
{
	if (updateData)
	{
		WeaponState::WeaponSubstateInfo info = *(static_cast<WeaponState::WeaponSubstateInfo*>(updateData));
		timer += info.dt;
	}

	if (timer > myWeapon->GetWinddownTime())
	{
		return WeaponState::WeaponSubstateTypes::READY_STATE;
	}

	return mySubType;
}
