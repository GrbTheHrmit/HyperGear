// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

struct InputStruct
{
	float accel = 0;
	float brake = 0;
	float steering = 0;

	InputStruct& operator+=(const InputStruct& other)
	{
		this->accel = FMath::Clamp(this->accel + other.accel, -1, 1);
		this->brake = FMath::Clamp(this->brake + other.brake, -1, 1);
		this->steering = FMath::Clamp(this->steering + other.steering, -1, 1);
		return *this;
	}

	InputStruct& operator-=(const InputStruct& other)
	{
		this->accel = FMath::Clamp(this->accel - other.accel, -1, 1);
		this->brake = FMath::Clamp(this->brake - other.brake, -1, 1);
		this->steering = FMath::Clamp(this->steering - other.steering, -1, 1);
		return *this;
	}

	InputStruct& operator*=(float other)
	{
		this->accel = FMath::Clamp(this->accel * other, -1, 1);
		this->brake = FMath::Clamp(this->brake * other, -1, 1);
		this->steering = FMath::Clamp(this->steering * other, -1, 1);
		return *this;
	}
};

InputStruct operator+(const InputStruct& a, const InputStruct& b)
{
	InputStruct result;
	result.accel = FMath::Clamp(a.accel + b.accel, -1, 1);
	result.brake = FMath::Clamp(a.brake + b.brake, -1, 1);
	result.steering = FMath::Clamp(a.steering + b.steering, -1, 1);
	return result;
}

InputStruct operator-(const InputStruct& a, const InputStruct& b)
{
	InputStruct result;
	result.accel = FMath::Clamp(a.accel - b.accel, -1, 1);
	result.brake = FMath::Clamp(a.brake - b.brake, -1, 1);
	result.steering = FMath::Clamp(a.steering - b.steering, -1, 1);
	return result;
}

InputStruct operator*(const InputStruct& a, float b)
{
	InputStruct result;
	result.accel = FMath::Clamp(a.accel * b, -1, 1);
	result.brake = FMath::Clamp(a.brake * b, -1, 1);
	result.steering = FMath::Clamp(a.steering * b, -1, 1);
	return result;
}
InputStruct operator*(float b, const InputStruct& a)
{
	InputStruct result;
	result.accel = FMath::Clamp(a.accel * b, -1, 1);
	result.brake = FMath::Clamp(a.brake * b, -1, 1);
	result.steering = FMath::Clamp(a.steering * b, -1, 1);
	return result;
}