// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileController.h"

#include "WeaponType.h"
#include "PawnController.h"

#include "ProjectileBPHolder.h"

#include "Kismet/GameplayStatics.h"

// SubType includes for spawning


TSubclassOf<AProjectileActor> ProjectileController::GetBPToSpawn()
{
	AProjectileBPHolder* bpHolder = Cast<AProjectileBPHolder>(UGameplayStatics::GetActorOfClass(myController->GetControlledPawn()->GetWorld(), AProjectileBPHolder::StaticClass()));

	if (bpHolder)
	{
		for (FProjectilePairing pair : bpHolder->pairingList)
		{
			if (pair.type == type)
			{
				return pair.bpClass;
			}
		}
	}

	return nullptr;
}

ProjectileController::ProjectileController(PawnController* i_controller) :
	myController(i_controller)
{}

ProjectileController::~ProjectileController()
{
	if (myActor)
	{
		myActor->Destroy();
		myActor = nullptr;
	}
}

AProjectileActor* ProjectileController::GetActor()
{
	if (!myActor)
	{
		FVector spawnLocation = myController->GetControlledPawn()->GetActorLocation() + (myController->GetControlledPawn()->GetActorForwardVector() * 100);
		TSubclassOf<AProjectileActor> spawnClass = GetBPToSpawn();
		
		if (spawnClass != nullptr)
		{
			myActor = myController->GetControlledPawn()->GetWorld()->SpawnActor<AProjectileActor>(spawnClass, spawnLocation, FRotator());

			if (myActor)
			{
				myActor->SetProjectileController(this);
			}
		}
	}
	return myActor;
}

void ProjectileController::TriggerExplosion(float radius)
{
	DrawDebugSphere(myActor->GetWorld(), myActor->GetActorLocation(), radius, 12, FColor::Red, false, 2);

	FCollisionQueryParams params;
	params.AddIgnoredActor(myActor);

	TArray<FHitResult> hitResults;

	bool hasHit = myActor->GetWorld()->SweepMultiByChannel(
		hitResults,
		myActor->GetActorLocation(),
		myActor->GetActorLocation(), // End at self since this is just an aoe
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(radius),
		params
	);

	if (hasHit)
	{
		for (FHitResult hit : hitResults)
		{
			AActor* hitActor = hit.GetActor();

			AControlledPawn* hitPawn = Cast<AControlledPawn>(hitActor);
			if (hitPawn)
			{
				
				HitPlayer(hitPawn->GetPawnController());
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Explosion Hit " + hitPawn->GetName()));
				DrawDebugSphere(myActor->GetWorld(), hit.ImpactPoint, 10.f, 12, FColor::Red, false, 5.0f);
			}
		}
	}
}

void ProjectileController::HitPlayer(PawnController* controller)
{
	HitInfo info;
	info.appliedEffects;
	info.damage = baseDamage;
	info.originator = myController;

	controller->ApplyHit(info);
}
