// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

struct sWheelSpacing
{
	float width;
	float length;
};

struct sBodyDimensions
{
	float width;
	float length;
	float height;
};

struct sVehicleInputs
{
	float acceleration;
	float brake;
	float steering;
	bool eBrake;
};

struct sWheelDimensions
{
	float radius;
	float width;
};

struct sFrictionValues
{
	float staticMu;
	float kinematicMu;
};