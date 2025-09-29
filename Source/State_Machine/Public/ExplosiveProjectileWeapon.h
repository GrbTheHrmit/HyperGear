// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponType.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API ExplosiveProjectileWeapon : public WeaponType
{
private:
	ExplosiveProjectileWeapon() : WeaponType()
	{
		windupTime = 0;
		fireTime = 0;
		winddownTime = 0;
		baseCooldown = 1.f;
		baseDamage = 10.f;
	}

	static ExplosiveProjectileWeapon* instance;

public:
	static WeaponType* GetWeaponInstance()
	{
		if (instance == nullptr)
		{
			instance = new ExplosiveProjectileWeapon();
		}

		return instance;
	}


	void Fire(PawnController* controller) override;


};
