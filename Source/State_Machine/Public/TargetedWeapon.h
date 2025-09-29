// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponType.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API TargetedWeapon : public WeaponType
{
private:
	TargetedWeapon() : WeaponType()
	{
		windupTime = 0.5f;
		fireTime = 1.f;
		winddownTime = 1.f;
		baseCooldown = 2.f;
		baseDamage = 50.f;
	}

	static TargetedWeapon* instance;

public:
	static WeaponType* GetWeaponInstance()
	{
		if (instance == nullptr)
		{
			instance = new TargetedWeapon();
		}

		return instance;
	}


	void Fire(PawnController* controller) override;
};
