// Fill out your copyright notice in the Description page of Project Settings.


#include "DeadState.h"

#include "HealthState.h"
#include "PawnController.h"

DeadState::DeadState(float max, float min, PawnController* i_controller) :
	HealthSubState(max, min, HealthState::HealthSubstateTypes::DEAD_STATE),
	myController(i_controller)
{}


void DeadState::Enter()
{
	myController->Explode();
	GEngine->AddOnScreenDebugMessage(5, 10, FColor::Red, TEXT("Dead"));
}

void DeadState::EnterRewind()
{
	myController->Explode();
	GEngine->AddOnScreenDebugMessage(5, 10, FColor::Red, TEXT("Dead by Rewind"));
}

uint8 DeadState::Update(void* updateData)
{
	if (updateData)
	{
		float currentHP = *(static_cast<float*>(updateData));
		if (currentHP > maxStateHP)
		{
			return HealthState::HealthSubstateTypes::HEALTHY_STATE;
		}
	}

	return mySubType;
}

void DeadState::Exit()
{
	myController->UnExplode();
	GEngine->AddOnScreenDebugMessage(5, 10, FColor::Red, TEXT("Revived"));
}

void DeadState::ExitRewind()
{
	myController->UnExplode();
	GEngine->AddOnScreenDebugMessage(5, 10, FColor::Red, TEXT("Revived by Rewind"));
}

