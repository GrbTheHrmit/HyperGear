// Fill out your copyright notice in the Description page of Project Settings.


#include "ExplosiveProjectileWeapon.h"

#include "ExplosiveProjectile.h"

ExplosiveProjectileWeapon* ExplosiveProjectileWeapon::instance = nullptr;

void ExplosiveProjectileWeapon::Fire(PawnController* controller)
{
	ExplosiveProjectile* projectileController = new ExplosiveProjectile(controller);

	FireProjectile(projectileController, FVector(3000, 0, 1000));
}
