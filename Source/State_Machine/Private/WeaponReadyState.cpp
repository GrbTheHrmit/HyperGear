// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponReadyState.h"

#include "WeaponState.h"

WeaponReadyState::WeaponReadyState(WeaponType* i_type) :
	WeaponSubState(i_type, WeaponState::WeaponSubstateTypes::READY_STATE)
{}

uint8 WeaponReadyState::Update(void* updateData)
{
	if (updateData)
	{
		WeaponState::WeaponSubstateInfo info = *(static_cast<WeaponState::WeaponSubstateInfo*>(updateData));
		if (info.input > 0)
		{
			if (myWeapon->GetWindupTime() > 0)
			{
				return WeaponState::WeaponSubstateTypes::WINDUP_STATE;
			}
			else
			{
				return WeaponState::WeaponSubstateTypes::FIRE_STATE;
			}
			
		}
	}

	return mySubType;
}
