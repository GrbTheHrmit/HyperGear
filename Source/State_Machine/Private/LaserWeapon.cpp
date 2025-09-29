// Fill out your copyright notice in the Description page of Project Settings.


#include "LaserWeapon.h"

LaserWeapon* LaserWeapon::instance = nullptr;

void LaserWeapon::Fire(PawnController* controller)
{
	FireLaser(controller, radius, maxDist, false);
}
