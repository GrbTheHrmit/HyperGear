// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "PawnController.h"


#include "CoreMinimal.h"

class AStatePawn;

/**
 * 
 */
class STATE_MACHINE_API CarController : public PawnController
{
public:
	CarController(AStatePawn* controlledPawn);

};
