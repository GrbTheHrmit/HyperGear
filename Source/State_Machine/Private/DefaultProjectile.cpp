// Fill out your copyright notice in the Description page of Project Settings.


#include "DefaultProjectile.h"

#include "ControlledPawn.h"

void DefaultProjectile::ProjectileTick(float dt)
{}

void DefaultProjectile::HandleOverlap(AActor* other, bool isOverlap)
{

	AControlledPawn* hitPawn = Cast<AControlledPawn>(other);
	if (hitPawn)
	{
		HitPlayer(hitPawn->GetPawnController());
	}

	GetActor()->Destroy();
	
}