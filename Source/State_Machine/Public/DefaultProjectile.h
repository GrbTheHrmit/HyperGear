// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ProjectileController.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API DefaultProjectile : public ProjectileController
{
public:
	DefaultProjectile(PawnController* i_spawner) : ProjectileController(i_spawner)
	{
		baseDamage = 10;
		type = EProjectileVisual::Default;
	}

	void ProjectileTick(float dt) override; // Called by actor tick
	void HandleOverlap(AActor* other, bool isOverlap) override; // Called by actor overlap
};
