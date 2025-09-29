// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponFireState.h"

#include "WeaponState.h"
#include "PawnController.h"

WeaponFireState::WeaponFireState(WeaponType* i_type, PawnController* i_controller) :
	WeaponSubState(i_type, WeaponState::WeaponSubstateTypes::FIRE_STATE),
	myController(i_controller)
{
	if (!myController)
	{
		GEngine->AddOnScreenDebugMessage(10, 5, FColor::Red, "null controller");
	}
}

uint8 WeaponFireState::Update(void* updateData)
{
	
	if (myWeapon && myController)
	{
		myWeapon->Fire(myController);
	}
	
	// Update Timer after firing so firetime of 0 fires a single shot
	if (updateData)
	{
		WeaponState::WeaponSubstateInfo info = *(static_cast<WeaponState::WeaponSubstateInfo*>(updateData));
		timer += info.dt;
	}

	if (timer > myWeapon->GetFireTime())
	{
		// Check to see if we have a winddown to transition to
		if (myWeapon->GetWinddownTime() > 0)
		{
			return WeaponState::WeaponSubstateTypes::WINDDOWN_STATE;
		}
		else
		{
			return WeaponState::WeaponSubstateTypes::READY_STATE;
		}
	}

	return mySubType;
}
