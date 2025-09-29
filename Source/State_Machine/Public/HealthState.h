// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "StateObject.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API HealthState : public StateObject
{
public:
	struct HealthStateData
	{
		float currentHealth;
	};

	constexpr static float LowPercentLimit = 0.2f;

	static enum HealthSubstateTypes : uint8
	{
		HEALTHY_STATE = 0,
		LOW_HEALTH_STATE = 1,
		DEAD_STATE = 2,

		NUM_STATES // Keep this last as a helper
	};

	HealthState(StateMachine* i_machine, PawnController* i_controlledPawn, float i_currentHP, float i_maxHP, uint8 i_priority = DefaultStatePriorities::genericHealthPriority) :
		StateObject(i_machine, i_controlledPawn, StateTypes::HEALTH_STATE, i_priority),
		maxHP(i_maxHP), currentHP(i_currentHP)
	{}

	uint8 GetMaxSubstates() override { return HealthSubstateTypes::NUM_STATES; }
	void PopulateSubstates() override;
	void HandleSubstateChange(uint8 previous, uint8 next) override final;
	void HandleSubstateRewind(uint8 current, uint8 rewind) override final;

	StateObject* UpdateState(float dt) override;
	StateObject* UpdateBlockedState(float dt) override;

	void GetStateData(void*& o_stateData) override final;
	void ApplyStateData(void* i_stateData) override final;

protected:
	float maxHP = 100;
	float currentHP = 0;
};