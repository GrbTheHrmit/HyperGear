// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ProjectileController.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API ExplosiveProjectile : public ProjectileController
{
public:
	ExplosiveProjectile(PawnController* i_spawner) : ProjectileController(i_spawner)
	{
		baseDamage = 20;
		type = EProjectileVisual::Explosive;
	}

	void ProjectileTick(float dt) override; // Called by actor tick
	void HandleOverlap(AActor* other, bool isOverlap) override; // Called by actor overlap
};
