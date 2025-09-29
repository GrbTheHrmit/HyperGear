// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AIBehaviorState.h"

#include "CoreMinimal.h"

/**
 * 
 */
class STATE_MACHINE_API AIFollowState : public AIBehaviorState
{
public:
	
	AIFollowState(StateMachine* i_machine, PawnController* i_controlledPawn, AActor* i_follow, float i_followDist = 800) :
		AIBehaviorState(i_machine, i_controlledPawn, DefaultStatePriorities::genericInputPriority - 1),
		followTarget(i_follow),
		followDist(i_followDist)
	{
		// For now I'm making this with a slightly higher priority than other ai behavior states and removing the others
		// I don't have a better way to override specific existing AI states until I add substate checking
		// Or maybe a way for states to remove/block themselves if they see another state of a type
		AddStateToRemoveMap(INPUT_STATE);
	}

	StateObject* UpdateState(float dt) override;
	StateObject* UpdateBlockedState(float dt) override;

private:
	AActor* followTarget = nullptr;
	float followDist;
};
