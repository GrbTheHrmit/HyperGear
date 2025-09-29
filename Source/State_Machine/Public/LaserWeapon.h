// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponType.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API LaserWeapon : public WeaponType
{
private:
	LaserWeapon() : WeaponType()
	{
		windupTime = 2.f;
		fireTime = 1.5f;
		winddownTime = 3.f;
		baseCooldown = 5.f;
		baseDamage = 50.f;
	}

	static LaserWeapon* instance;

public:
	static WeaponType* GetWeaponInstance()
	{
		if (instance == nullptr)
		{
			instance = new LaserWeapon();
		}

		return instance;
	}


	void Fire(PawnController* controller) override;

private:
	float radius = 20;
	float maxDist = 5000;
};
