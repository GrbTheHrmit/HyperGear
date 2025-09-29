// Fill out your copyright notice in the Description page of Project Settings.

#include "AIBehaviors.h"

#include "PawnController.h"

InputStruct AIBehaviors::TargetSpeed(PawnController* i_pawn, float i_target)
{
	InputStruct input;

	float speedDiff = i_target - i_pawn->GetVehicleMovement()->GetSpeed();

	if (speedDiff < 0)
	{
		input.brake = -speedDiff / i_pawn->GetVehicleMovement()->GetBrakeStrength();
		input.brake = FMath::Clamp(input.brake, 0.f, 1.f);
		speedDiff += input.brake * i_pawn->GetVehicleMovement()->GetBrakeStrength();
	}

	input.accel = speedDiff / i_pawn->GetVehicleMovement()->GetAccelStrength();
	input.accel = FMath::Clamp(input.accel, -1, 1);

	return input;
}

InputStruct AIBehaviors::SteerTowardsLocation(PawnController* i_pawn, FVector i_worldLocation)
{
	InputStruct input;

	FVector targetVector = i_worldLocation - i_pawn->GetControlledPawn()->GetActorLocation();
	targetVector.Z = 0; // We cant affect height with steering
	targetVector.Normalize();

	FVector forwardXY = i_pawn->GetControlledPawn()->GetActorForwardVector();
	forwardXY.Z = 0;
	forwardXY.Normalize();

	FVector cross = FVector::CrossProduct(targetVector, forwardXY);
	float angle = FMath::Acos(FVector::DotProduct(targetVector, forwardXY));

	if (FVector::DotProduct(FVector(0, 0, 1), cross) > 0)
	{
		angle = -angle;
	}

	input.steering = FMath::Clamp(angle / i_pawn->GetVehicleMovement()->GetMaxSteer(), -1, 1);

	return input;
}

InputStruct AIBehaviors::SeekLocation(PawnController* i_pawn, FVector i_worldLocation)
{
	InputStruct input = SteerTowardsLocation(i_pawn, i_worldLocation);
	input.accel = 1;

	return input;
}

InputStruct AIBehaviors::SeekActor(PawnController* i_pawn, AActor* i_actor)
{
	FVector myLocation = i_pawn->GetControlledPawn()->GetActorLocation();
	FVector predictedLocation = i_actor->GetActorLocation() + i_actor->GetVelocity();

	float predictDot = FVector::DotProduct(i_actor->GetActorLocation() - myLocation, predictedLocation - myLocation);
	// Make sure we dont accidentally predict further than our location
	if (predictDot < 0)
	{
		predictedLocation = i_actor->GetActorLocation() + (i_actor->GetVelocity() * predictDot);
	}

	InputStruct input = SeekLocation(i_pawn, predictedLocation);
	return input;
}

InputStruct AIBehaviors::ArriveLocation(PawnController* i_pawn, FVector i_worldLocation)
{
	InputStruct input = SteerTowardsLocation(i_pawn, i_worldLocation);

	float outerDist = 1200;
	float innerDist = 200;

	float dist = (i_worldLocation - i_pawn->GetControlledPawn()->GetActorLocation()).Length();
	if (dist > outerDist)
	{
		input.accel = 1;
	}
	else if (dist > innerDist)
	{
		float ratio = (dist - innerDist) / (outerDist - innerDist);
		input += TargetSpeed(i_pawn, i_pawn->GetVehicleMovement()->GetMaxSpeed() * ratio);
	}

	return input;
}

InputStruct AIBehaviors::AvoidActor(PawnController* i_pawn, AActor* i_actor)
{
	FVector myLocation = i_pawn->GetControlledPawn()->GetActorLocation();
	FVector predictedLocation = i_actor->GetActorLocation() + i_actor->GetVelocity();

	float predictDot = FVector::DotProduct(i_actor->GetActorLocation() - myLocation, predictedLocation - myLocation);
	// Make sure we dont accidentally predict further than our location
	if (predictDot < 0)
	{
		predictedLocation = i_actor->GetActorLocation();
	}

	FVector diff = predictedLocation - myLocation;

	InputStruct input = SeekLocation(i_pawn, myLocation + 2 * diff);
	input.steering = FMath::Clamp(input.steering * -5, -1, 1); // exaggerate steering
	return input;
}

InputStruct AIBehaviors::FollowActor(PawnController* i_pawn, AActor* i_actor, float followDist)
{
	FVector targetLocation = i_actor->GetActorLocation() - i_actor->GetActorForwardVector() * followDist;
	InputStruct input = SteerTowardsLocation(i_pawn, targetLocation);

	float dist = (targetLocation - i_pawn->GetControlledPawn()->GetActorLocation()).Length();
	if (dist > followDist * 1.5f)
	{
		input.accel = 1;
	}
	else
	{
		input += TargetSpeed(i_pawn, i_actor->GetVelocity().Length());
	}

	return input;
}
