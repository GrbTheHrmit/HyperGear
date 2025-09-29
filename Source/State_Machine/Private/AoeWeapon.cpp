// Fill out your copyright notice in the Description page of Project Settings.


#include "AoeWeapon.h"

AoeWeapon* AoeWeapon::instance = nullptr;

void AoeWeapon::Fire(PawnController* controller)
{
	FireAOE(controller, radius);
}
