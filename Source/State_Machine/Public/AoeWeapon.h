// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponType.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AoeWeapon : public WeaponType
{
private:
	AoeWeapon() : WeaponType()
	{
		windupTime = 0.2f;
		fireTime = 1.f;
		winddownTime = 0;
		baseCooldown = 2.f;
		baseDamage = 10.f;
	}

	static AoeWeapon* instance;

public:

	static WeaponType* GetWeaponInstance()
	{
		if (instance == nullptr)
		{
			instance = new AoeWeapon();
		}
		return instance;
	}
	

	void Fire(PawnController* controller) override;

private:
	float radius = 100.f;
};

