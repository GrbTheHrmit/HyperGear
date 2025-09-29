// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponDefinitions.h"

class PawnController;

struct HitInfo
{
	PawnController* originator = nullptr;
	TArray<WEAPON_EFFECTS> appliedEffects;
	float damage;
	
};

struct IHittable
{
	float health = 100;
	virtual void ApplyHit(HitInfo hitInfo) = 0;
	virtual inline ~IHittable() = 0;
};
IHittable::~IHittable() {}

