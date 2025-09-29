// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "HealthSubState.h"

#include "CoreMinimal.h"

class PawnController;

/**
 * 
 */
class STATE_MACHINE_API DeadState : public HealthSubState
{
public:
	DeadState(float max, float min, PawnController* i_controller);

	void Enter() override;
	void EnterRewind() override;
	uint8 Update(void* updateData = nullptr) override;
	void Exit() override;
	void ExitRewind() override;

private:
	PawnController* myController = nullptr;
};
