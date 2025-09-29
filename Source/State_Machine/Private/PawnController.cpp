// Fill out your copyright notice in the Description page of Project Settings.


#include "PawnController.h"

#include "BlackboardVariableNames.h"

#include "WeaponState.h"
#include "MovementState.h"
#include "HealthState.h"

#include "AIControlledPawn.h"

PawnController::PawnController(AControlledPawn* controlledPawn) :
	myPawn(controlledPawn),
	myStateMachine(),
	myVehicleMovement(controlledPawn),
	myWeapons(),
	rewindTimer(minRewindTime)
{
	// create and put a state for movement
	myStateMachine.AddState(new MovementState(&myStateMachine, this, &myVehicleMovement));
	//myStateMachine.AddState(new HealthState(&myStateMachine, this, 50, 50));
}

void PawnController::TickController(float DeltaTime)
{
	if (!activatedRewind && rewindTimer >= minRewindTime)
	{
		if (rewindCD > 0)
		{
			rewindCD -= DeltaTime;
		}

		myStateMachine.Update(DeltaTime);
	}
	else
	{
		rewindTimer += DeltaTime;
		// Must wait as long as you rewound to go again
		rewindCD = rewindTimer * rewindFactor;
		GEngine->AddOnScreenDebugMessage(8, 2, FColor::Red, FString::Printf(TEXT("Rewind Time: %f, (%f)"), rewindTimer, rewindTimer * rewindFactor));
		myStateMachine.UpdateRewind(DeltaTime * rewindFactor);

		// Force end if max time is up
		if (rewindTimer >= maxRewindTime)
		{
			activatedRewind = false;

		}
	}
}

void PawnController::ProcessNewInput(InputStruct i_input)
{
	myStateMachine.ProcessInput(i_input);
}

void PawnController::AddWeapon(WeaponType* type)
{
	if (!myWeapons.Contains(type))
	{
		myWeapons.Add(type);
		myStateMachine.AddState(new WeaponState(&myStateMachine, this, type));
	}
}

void PawnController::FireWeapon(int idx)
{
	if (myWeapons.IsValidIndex(idx))
	{
		myStateMachine.PutValueOnBoard(FIREINPUT, 1.f);
	}
}

void PawnController::ReleaseFireWeapon(int idx)
{
	if (myWeapons.IsValidIndex(idx))
	{
		myStateMachine.PutValueOnBoard(FIREINPUT, 0);
	}
}

void PawnController::Revive()
{
	myStateMachine.PutValueOnBoard(REVIVE, 1);
}

void PawnController::StartRewind()
{
	if (rewindCD <= 0)
	{
		rewindTimer = 0;
		activatedRewind = true;
	}
}

void PawnController::EndRewind()
{
	activatedRewind = false;
}

void PawnController::ApplyHit(HitInfo hitInfo)
{
	myStateMachine.PutValueOnBoard(DAMAGE, hitInfo.damage);
}
