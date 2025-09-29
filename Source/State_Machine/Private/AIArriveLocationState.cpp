// Fill out your copyright notice in the Description page of Project Settings.

#include "AIArriveLocationState.h"

#include "BlackboardVariableNames.h"
#include "StateMachine.h"

StateObject* AIArriveLocationState::Update(float dt)
{

	float avoidStr = 0;
	myMachine->GetValueFromBoard(AVOIDSTRENGTH, avoidStr);

	InputStruct inputs = AIBehaviors::ArriveLocation(myController, targetLocation) * (1 - avoidStr);
	myMachine->AddToValueOnBoard(ACCELINPUT, inputs.accel);
	myMachine->AddToValueOnBoard(BRAKEINPUT, inputs.brake);
	myMachine->AddToValueOnBoard(STEERINPUT, inputs.steering);

	return this;
}

StateObject* AIArriveLocationState::UpdateBlocked(float dt)
{
	return this;
}
