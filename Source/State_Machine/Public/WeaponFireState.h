// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponSubState.h"

#include "CoreMinimal.h"

class PawnController;

/**
 * 
 */
class STATE_MACHINE_API WeaponFireState : public WeaponSubState
{
public:
	WeaponFireState(WeaponType* i_type, PawnController* i_controller);

	uint8 Update(void* updateData = nullptr);

private:
	PawnController* myController = nullptr;

};
