// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetedWeapon.h"

TargetedWeapon* TargetedWeapon::instance = nullptr;

void TargetedWeapon::Fire(PawnController* controller)
{
	FireTargeted(controller, nullptr);
}
