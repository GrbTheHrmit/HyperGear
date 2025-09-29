// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "InputDefinitions.h"

#include "CoreMinimal.h"

class PawnController;

/**
 * 
 */
static class STATE_MACHINE_API AIBehaviors
{
public:
	static InputStruct TargetSpeed(PawnController* i_pawn, float i_target);
	static InputStruct SteerTowardsLocation(PawnController* i_pawn, FVector i_worldLocation);
	static InputStruct SeekLocation(PawnController* i_pawn, FVector i_worldLocation);
	// Seek Location but takes actor speed into account
	static InputStruct SeekActor(PawnController* i_pawn, AActor* i_actor);

	static InputStruct ArriveLocation(PawnController* i_pawn, FVector i_worldLocation);
	static InputStruct AvoidActor(PawnController* i_pawn, AActor* i_actor);

	static InputStruct FollowActor(PawnController* i_pawn, AActor* i_actor, float followDist);
};
