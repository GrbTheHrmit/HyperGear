// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

static class DefaultStatePriorities
{
public:
	const static uint8 genericHealthPriority = 16; // Highest Priority outside of special cases

	const static uint8 genericEffectPriority = 32;
	const static uint8 topInputPriority = 33; // Highest priority input states
	const static uint8 genericInputPriority = 64;
	const static uint8 genericWheelPriority = 100;
	const static uint8 genericMovementPriority = 120;
	const static uint8 genericWeaponPriority = 200;

	const static uint8 MAX_STATES = 16; // because we use a uint16 bit map
};

enum StateTypes : uint8
{
	HEALTH_STATE = 0,
	EFFECT_STATE = 1,
	INPUT_STATE = 2,
	MOVEMENT_STATE = 3,
	WHEEL_STATE = 4,
	WEAPON_STATE = 5,

	NUM_STATES // Keep this last
};

inline uint16 GetStateBitMap(StateTypes type)
{
	return 0x01 << type;
}

inline uint16 GetStateBitMap(uint16 type)
{
	return 0x01 << type;
}
