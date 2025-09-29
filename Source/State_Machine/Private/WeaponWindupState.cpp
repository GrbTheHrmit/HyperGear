// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponWindupState.h"

#include "WeaponState.h"

WeaponWindupState::WeaponWindupState(WeaponType* i_type) :
	WeaponSubState(i_type, WeaponState::WeaponSubstateTypes::WINDUP_STATE)
{}

uint8 WeaponWindupState::Update(void* updateData)
{
	if (updateData)
	{
		WeaponState::WeaponSubstateInfo info = *(static_cast<WeaponState::WeaponSubstateInfo*>(updateData));
		timer += info.dt;

	}

	if (timer > myWeapon->GetWindupTime())
	{
		return WeaponState::WeaponSubstateTypes::FIRE_STATE;
	}
		
	return mySubType;
}
