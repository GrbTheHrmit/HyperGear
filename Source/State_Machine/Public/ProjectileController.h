// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ProjectileActor.h"
#include "WeaponDefinitions.h"

#include "CoreMinimal.h"

class WeaponType;
class PawnController;

/**
 * This is the Sandbox Super class for all projectiles
 */
class STATE_MACHINE_API ProjectileController
{
public:

	ProjectileController(PawnController* i_spawner);
	virtual ~ProjectileController();

	AProjectileActor* GetActor();
	UPrimitiveComponent* GetPhysicsComponent()
	{
		if (GetActor())
		{
			return myActor->GetPhysicsComponent();
		}

		return nullptr;
	}

	//virtual functions for our paired actor to call
	virtual void ProjectileTick(float dt) = 0; // Called by actor tick
	virtual void HandleOverlap(AActor* other, bool isOverlap) = 0; // Called by actor overlap

	void SetTargetActor(AActor* i_target) { myTarget = i_target; }
	void SetTravelVector(FVector i_vec) { myPropelVector = i_vec; }

protected:
	void HitPlayer(PawnController* controller);

	// Travel Functions
	void SeekTarget(float dt);
	void TravelPropelled(float dt);

	// Effect Functions
	void TriggerExplosion(float radius);

private:
	TSubclassOf<AProjectileActor> GetBPToSpawn();

	AProjectileActor* myActor = nullptr;

protected:
	PawnController* myController = nullptr;
	EProjectileVisual type = EProjectileVisual::Default;

	AActor* myTarget = nullptr;
	FVector myPropelVector;

	float myTravelSpeed;
	float baseDamage;

};
