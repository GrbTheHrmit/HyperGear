// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "StateObject.h"
#include "WeaponType.h"

#include "CoreMinimal.h"


/**
 * 
 */
class STATE_MACHINE_API WeaponState : public StateObject
{
public:
	struct WeaponStateData
	{
		float currentStateTimer;
		float currentCooldown;
	};

	struct WeaponSubstateInfo
	{
		float dt = 0;
		float input = 0;
	};

	static enum WeaponSubstateTypes : uint8
	{
		READY_STATE = 0,
		WINDUP_STATE = 1,
		FIRE_STATE = 2,
		WINDDOWN_STATE = 3,

		NUM_STATES // Keep this last as a helper
	};

	WeaponState(StateMachine* i_machine, PawnController* i_controlledPawn, WeaponType* i_type, uint8 i_priority = DefaultStatePriorities::genericWeaponPriority) :
		StateObject(i_machine, i_controlledPawn, StateTypes::WEAPON_STATE, i_priority),
		myType(i_type)
	{}

	uint8 GetMaxSubstates() override { return WeaponSubstateTypes::NUM_STATES; }
	virtual void PopulateSubstates() override;
	void HandleSubstateChange(uint8 previous, uint8 next) override final;
	void HandleSubstateRewind(uint8 current, uint8 rewind) override final;

	virtual StateObject* UpdateState(float dt) override;
	virtual StateObject* UpdateBlockedState(float dt) override;

	void GetStateData(void*& o_stateData) override final;
	void ApplyStateData(void* i_stateData) override final;

protected:
	WeaponType* myType = nullptr;
	
	float coolDownTimer = 0;

	float recordFrequency = 0.4f;
	float recordTimer = 0;
};
