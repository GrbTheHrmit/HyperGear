// Copyright Epic Games, Inc. All Rights Reserved.

#include "State_MachineGameMode.h"
#include "State_MachinePlayerController.h"

AState_MachineGameMode::AState_MachineGameMode()
{
	PlayerControllerClass = AState_MachinePlayerController::StaticClass();
}
