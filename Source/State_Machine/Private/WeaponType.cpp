// Fill out your copyright notice in the Description page of Project Settings.

#include "WeaponType.h"
#include "PawnController.h"

#include "GameFramework/Actor.h"

void WeaponType::HitPlayer(PawnController* origin, PawnController* i_target)
{
	if (i_target)
	{
		HitInfo info;
		info.originator = origin;
		info.appliedEffects = hitEffects;
		info.damage = baseDamage;

		i_target->ApplyHit(info);
	}
}

void WeaponType::FireProjectile(ProjectileController* type, FVector force)
{
	UPrimitiveComponent* projectileActor = type->GetPhysicsComponent();
	if (projectileActor)
	{
		projectileActor->AddImpulse(force);
		GEngine->AddOnScreenDebugMessage(2, 10, FColor::Cyan, FString::Printf(TEXT("here")));
	}
}

void WeaponType::FireLaser(PawnController* controller, float radius, float maxDist, bool stopOnHit)
{
	FVector start = controller->GetControlledPawn()->GetActorLocation();
	FVector end = start + (controller->GetAimDirection() * maxDist);

	FCollisionQueryParams params;
	params.AddIgnoredActor(controller->GetControlledPawn());
	params.bDebugQuery = true;
	
	if (stopOnHit)
	{
		FHitResult hitResult;

		bool hasHit = controller->GetControlledPawn()->GetWorld()->SweepSingleByChannel(
			hitResult,
			start,
			end,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(radius),
			params
		);

		DrawDebugLine(controller->GetControlledPawn()->GetWorld(), start, end, FColor::Green, false, -1, 0, radius);

		if (hasHit)
		{
			AActor* hitActor = hitResult.GetActor();

			AControlledPawn* hitPawn = Cast<AControlledPawn>(hitActor);
			if (hitPawn)
			{
				HitPlayer(controller, hitPawn->GetPawnController());
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Laser Hit " + hitPawn->GetName()));
				
			}
		}
	}
	else // Multi cast and propogate all hits
	{
		TArray<FHitResult> hitResults;

		bool hasHit = controller->GetControlledPawn()->GetWorld()->SweepMultiByChannel(
			hitResults,
			start,
			end,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(radius),
			params
		);

		DrawDebugLine(controller->GetControlledPawn()->GetWorld(), start, end, FColor::Green, false, -1, 0, radius);

		if (hasHit)
		{
			for (FHitResult hit : hitResults)
			{
				AActor* hitActor = hit.GetActor();

				AControlledPawn* hitPawn = Cast<AControlledPawn>(hitActor);
				if (hitPawn)
				{
					HitPlayer(controller, hitPawn->GetPawnController());
					GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Laser Hit " + hitPawn->GetName()));
					
				}
			}
		}
	}
	
}

void WeaponType::FireAOE(PawnController* controller, float radius)
{
	FVector start = controller->GetControlledPawn()->GetActorLocation();

	FCollisionQueryParams params;
	params.AddIgnoredActor(controller->GetControlledPawn());

	TArray<FHitResult> hitResults;

	bool hasHit = controller->GetControlledPawn()->GetWorld()->SweepMultiByChannel(
		hitResults,
		start,
		start, // End at self since this is just an aoe
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(radius),
		params
	);

	DrawDebugSphere(controller->GetControlledPawn()->GetWorld(), start, radius, 12, FColor::Red, false);

	if (hasHit)
	{
		for (FHitResult hit : hitResults)
		{
			AActor* hitActor = hit.GetActor();

			AControlledPawn* hitPawn = Cast<AControlledPawn>(hitActor);
			if (hitPawn)
			{
				HitPlayer(controller, hitPawn->GetPawnController());
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("AOE Hit " + hitPawn->GetName()));
				DrawDebugSphere(controller->GetControlledPawn()->GetWorld(), hit.ImpactPoint, 10.f, 12, FColor::Red, false, 5.0f);
			}
		}
	}
}

void WeaponType::FireTargeted(PawnController* controller, AActor* i_target)
{
	if (!i_target) return;

	AControlledPawn* pawnTarget = Cast<AControlledPawn>(i_target);

	if (pawnTarget)
	{
		HitPlayer(controller, pawnTarget->GetPawnController());
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Targeted Hit " + pawnTarget->GetName()));
	}
}
