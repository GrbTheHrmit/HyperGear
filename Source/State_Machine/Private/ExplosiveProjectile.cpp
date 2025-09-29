// Fill out your copyright notice in the Description page of Project Settings.


#include "ExplosiveProjectile.h"

void ExplosiveProjectile::ProjectileTick(float dt)
{
}

void ExplosiveProjectile::HandleOverlap(AActor* other, bool isOverlap)
{
	TriggerExplosion(100);

	GetActor()->Destroy();
}
