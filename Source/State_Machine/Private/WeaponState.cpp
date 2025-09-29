// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponState.h"

#include "StateMachine.h"
#include "BlackboardVariableNames.h"

#include "WeaponReadyState.h"
#include "WeaponWindupState.h"
#include "WeaponFireState.h"
#include "WeaponWinddownState.h"

#include "WeaponSubState.h"

void WeaponState::PopulateSubstates()
{
	if (substateArray != nullptr)
	{
		// TODO POPULATE
		substateArray[WeaponSubstateTypes::READY_STATE] = new WeaponReadyState(myType);
		substateArray[WeaponSubstateTypes::WINDUP_STATE] = new WeaponWindupState(myType);
		substateArray[WeaponSubstateTypes::FIRE_STATE] = new WeaponFireState(myType, myController);
		substateArray[WeaponSubstateTypes::WINDDOWN_STATE] = new WeaponWinddownState(myType);

		SwitchCurrentState(WeaponSubstateTypes::READY_STATE);
	}

}

void WeaponState::HandleSubstateChange(uint8 previous, uint8 next)
{

	if (previous == WeaponSubstateTypes::FIRE_STATE)
	{
		coolDownTimer = myType->GetCooldown();
	}
}

void WeaponState::HandleSubstateRewind(uint8 current, uint8 rewind)
{}

StateObject* WeaponState::UpdateState(float dt)
{
	
	WeaponSubstateInfo info = { dt, 0 };
	if (coolDownTimer <= 0)
	{
		// Force Ready state if the cooldown is up
		if (currentSubstate != WeaponSubstateTypes::READY_STATE)
		{
			SwitchCurrentState(WeaponSubstateTypes::READY_STATE);
		}
		myMachine->GetValueFromBoard(FIREINPUT, info.input);
	}
	else
	{
		coolDownTimer -= dt;
	}

	SwitchCurrentState(substateArray[currentSubstate]->Update(&info));


	recordTimer += dt;
	if (recordTimer > recordFrequency)
	{
		RecordCurrentState();
		recordTimer = 0;
	}


	return this;
}

StateObject* WeaponState::UpdateBlockedState(float dt)
{
	// Need to still update timers for animations
	if (currentSubstate != WeaponSubstateTypes::FIRE_STATE)
	{
		WeaponSubstateInfo info = { dt, 0 };
		SwitchCurrentState(substateArray[currentSubstate]->Update(&info));
	}
	
	// Also tick cooldown
	if (coolDownTimer > 0)
	{
		coolDownTimer -= dt;
	}

	return this;
}

void WeaponState::GetStateData(void*& o_stateData)
{
	// Instantiate new struct if needed
	if (o_stateData == nullptr)
	{
		o_stateData = new WeaponStateData();
	}

	WeaponStateData* weaponData = static_cast<WeaponStateData*>(o_stateData);
	weaponData->currentCooldown = coolDownTimer;
	weaponData->currentStateTimer = reinterpret_cast<WeaponSubState*>(substateArray[currentSubstate])->GetSubstateTimer();

}

void WeaponState::ApplyStateData(void* i_stateData)
{
	if (i_stateData == nullptr) return;

	WeaponStateData* weaponData = static_cast<WeaponStateData*>(i_stateData);
	coolDownTimer = weaponData->currentCooldown;
	reinterpret_cast<WeaponSubState*>(substateArray[currentSubstate])->SetCurrentTimer(weaponData->currentStateTimer);

	// For syncing animations and stuff
	substateArray[currentSubstate]->RefreshState();
}
