// Fill out your copyright notice in the Description page of Project Settings.


#include "CarController.h"

#include "StatePawn.h"

#include "AoeWeapon.h"
#include "LaserWeapon.h"
#include "ProjectileWeapon.h"
#include "ExplosiveProjectileWeapon.h"

#include "HealthState.h"


CarController::CarController(AStatePawn* controlledPawn) : PawnController(controlledPawn)
{
	// Initialize queue with an idle state
	//myStateMachine.AddState(new IdleState(&myStateMachine, this));
	//AddWeapon(AoeWeapon::GetWeaponInstance());
	//AddWeapon(LaserWeapon::GetWeaponInstance());
	AddWeapon(ExplosiveProjectileWeapon::GetWeaponInstance());

	myStateMachine.AddState(new HealthState(&myStateMachine, this, 50, 50));
	myStateMachine.InitStates();
}