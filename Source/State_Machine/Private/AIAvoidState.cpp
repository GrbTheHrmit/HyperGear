// Fill out your copyright notice in the Description page of Project Settings.

#include "AIAvoidState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"

#include "AIFollowState.h"

StateObject* AIAvoidState::Update(float dt)
{
	float minAvoidDist = 500;
	float maxAvoidDist = 2000;

	if (avoidActor)
	{
		float dist = (avoidActor->GetActorLocation() - myController->GetControlledPawn()->GetActorLocation()).Length();

		if (dist < minAvoidDist * 0.5f)
		{
			ExitState();
			AIFollowState* newState = new AIFollowState(myMachine, myController, avoidActor, 300);
			return newState;
		}

		float ratio = 1 - FMath::Clamp((dist - minAvoidDist) / (maxAvoidDist - minAvoidDist), 0, 1);

		ratio = FMath::Pow(FMath::Log2(ratio + 1), 0.8f);

		GEngine->AddOnScreenDebugMessage(2, 10, FColor::Cyan, FString::Printf(TEXT("avoid %f"), ratio));

		myMachine->PutValueOnBoard(AVOIDSTRENGTH, ratio);

		InputStruct inputs = AIBehaviors::AvoidActor(myController, avoidActor) * ratio; // Scale values based on distance

		myMachine->AddToValueOnBoard(ACCELINPUT, inputs.accel);
		myMachine->AddToValueOnBoard(BRAKEINPUT, inputs.brake);
		myMachine->AddToValueOnBoard(STEERINPUT, inputs.steering);
	}

	return this;
}

StateObject* AIAvoidState::UpdateBlocked(float dt)
{
	return this;
}
