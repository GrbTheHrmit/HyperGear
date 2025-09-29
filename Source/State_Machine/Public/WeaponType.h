// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "ProjectileController.h"

#include "WeaponDefinitions.h"

class PawnController;

/**
 * 
 */
class STATE_MACHINE_API WeaponType
{
public:
	virtual ~WeaponType() {}

	virtual void Fire(PawnController* controller) = 0;

	float GetCooldown() { return baseCooldown; }
	float GetDamage() { return baseDamage; }

	float GetWindupTime() { return windupTime; }
	float GetFireTime() { return fireTime; }
	float GetWinddownTime() { return winddownTime; }

	void HitPlayer(PawnController* origin, PawnController* i_target);

protected:
	WeaponType() : hitEffects()
	{}

	// Functions for Firing
	void FireProjectile(ProjectileController* type, FVector force);
	void FireLaser(PawnController* controller, float radius, float maxDist = 10000, bool stopOnHit = true);
	void FireAOE(PawnController* controller, float radius); // AOE around self, projectile aoes handled by fire projectile
	void FireTargeted(PawnController* controller, AActor* i_target);

	// Helpers for firing projectiles
	FVector GetTargetForce(FVector target, float timeToTarget);

	TArray<WEAPON_EFFECTS> hitEffects;

	float baseCooldown = 0;
	float baseDamage = 0;

	// These divide the parts of firing for animation and timing purposes
	float windupTime = 0;
	float fireTime = 0; // 0 Fire time indicates 1 fire frame
	float winddownTime = 0;
};
