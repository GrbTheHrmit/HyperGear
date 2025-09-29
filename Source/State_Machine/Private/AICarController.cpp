// Fill out your copyright notice in the Description page of Project Settings.


#include "AICarController.h"

#include "AIControlledPawn.h"

#include "BlackboardVariableNames.h"

#include "AoeWeapon.h"
#include "LaserWeapon.h"
#include "ProjectileWeapon.h"
#include "ExplosiveProjectileWeapon.h"

#include "HealthState.h"

#include "AISeekPlayerState.h"
#include "AIArriveLocationState.h"
#include "AIAvoidState.h"

#include "Kismet\GameplayStatics.h"
#include "StatePawn.h"

AICarController::AICarController(AAIControlledPawn* controlledPawn) : PawnController(controlledPawn)
{
	// Initialize queue with an idle state
	//myStateMachine.AddState(new IdleState(&myStateMachine, this));
	//AddWeapon(AoeWeapon::GetWeaponInstance());
	//AddWeapon(LaserWeapon::GetWeaponInstance());
	//AddWeapon(ExplosiveProjectileWeapon::GetWeaponInstance());

	//myStateMachine.AddState(new HealthState(&myStateMachine, this, 50, 50));
	myVehicleMovement.SetSmoothSteer(false);
	myVehicleMovement.SetMaxSpeed(800);
	myVehicleMovement.SetAccelStrength(350);

	myStateMachine.InitStates();
}

void AICarController::TickController(float DeltaTime)
{
	// create and put state for auto inputs if it doesnt exist
	if (!myStateMachine.HasState(INPUT_STATE))
	{
		AStatePawn* targetActor = Cast<AStatePawn>(UGameplayStatics::GetActorOfClass(myPawn->GetWorld(), AStatePawn::StaticClass()));
		if (targetActor)
		{
			myStateMachine.AddState(new AISeekPlayerState(&myStateMachine, this, targetActor));
			//myStateMachine.AddState(new AIAvoidState(&myStateMachine, this, targetActor));
			//myStateMachine.AddState(new AIArriveLocationState(&myStateMachine, this, FVector(-1000, 0, 0)));
		}
	}

	// AIs will set their own inputs through behaviors every update frame
	myStateMachine.PutValueOnBoard(ACCELINPUT, 0);
	myStateMachine.PutValueOnBoard(BRAKEINPUT, 0);
	myStateMachine.PutValueOnBoard(STEERINPUT, 0);

	myStateMachine.Update(DeltaTime);
}
