// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileWeapon.h"

#include "DefaultProjectile.h"

ProjectileWeapon* ProjectileWeapon::instance = nullptr;

void ProjectileWeapon::Fire(PawnController* controller)
{
	DefaultProjectile* projectileController = new DefaultProjectile(controller);

	FireProjectile(projectileController, FVector(3000, 0, 1000));
}
