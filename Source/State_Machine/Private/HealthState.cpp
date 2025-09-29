// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthState.h"

#include "StateMachine.h"

#include "BlackboardVariableNames.h"

#include "HealthyState.h"
#include "LowHealthState.h"
#include "DeadState.h"

void HealthState::PopulateSubstates()
{
	if (substateArray != nullptr)
	{
		substateArray[HealthSubstateTypes::HEALTHY_STATE] = new HealthyState(maxHP, maxHP * 0.25f);
		substateArray[HealthSubstateTypes::LOW_HEALTH_STATE] = new LowHealthState(maxHP * 0.33f, 0);
		substateArray[HealthSubstateTypes::DEAD_STATE] = new DeadState(0, 0, myController);

		SwitchCurrentState(HealthSubstateTypes::HEALTHY_STATE);
	}

}

void HealthState::HandleSubstateChange(uint8 previous, uint8 next)
{
	if (next == HealthSubstateTypes::DEAD_STATE)
	{
		BlockAll();
	}
	else if (previous == HealthSubstateTypes::DEAD_STATE)
	{
		ClearBlockMap();
	}
}

void HealthState::HandleSubstateRewind(uint8 current, uint8 rewind)
{
	// This uses the same logic for death blocking stuff
	HandleSubstateChange(current, rewind);
}

StateObject* HealthState::UpdateState(float dt)
{
	float dmg;
	if (myMachine->GetValueFromBoard(DAMAGE, dmg))
	{
		if (dmg != 0)
		{
			currentHP -= dmg;
			myMachine->PutValueOnBoard(DAMAGE, 0);
			RecordCurrentState();
		}
	}

	SwitchCurrentState(substateArray[currentSubstate]->Update(&currentHP));
	GEngine->AddOnScreenDebugMessage(0, 10, FColor::Red, FString::Printf(TEXT("HP is ")) + std::to_string(currentHP).c_str() + " out of " + std::to_string(maxHP).c_str());
	
	myController->SetOverheatPercent(1 - (currentHP / maxHP));

    return this;
}

StateObject* HealthState::UpdateBlockedState(float dt)
{
	return this;
}

void HealthState::GetStateData(void*& o_stateData)
{
	// Instantiate new struct if needed
	if (o_stateData == nullptr)
	{
		o_stateData = new HealthStateData();
	}

	static_cast<HealthStateData*>(o_stateData)->currentHealth = currentHP;

}

void HealthState::ApplyStateData(void* i_stateData)
{
	if (i_stateData == nullptr) return;

	currentHP = static_cast<HealthStateData*>(i_stateData)->currentHealth;
	myController->SetOverheatPercent(1 - (currentHP / maxHP));

	// Shouldnt really need to update rewind states since they just check health changes
	//substateArray[currentSubstate]->Update(&currentHP);
	
}
