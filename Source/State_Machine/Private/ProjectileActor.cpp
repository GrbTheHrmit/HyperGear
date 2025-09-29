// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileActor.h"

#include "ProjectileController.h"

#include "Kismet/GameplayStatics.h"

// Sets default values
AProjectileActor::AProjectileActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AProjectileActor::BeginPlay()
{
	Super::BeginPlay();

	physicsComponent = Cast<UPrimitiveComponent>(GetRootComponent());
	if (physicsComponent)
	{
		physicsComponent->SetSimulatePhysics(true);

		physicsComponent->OnComponentBeginOverlap.AddDynamic(this, &AProjectileActor::OnOverlapBegin);
	}
}

void AProjectileActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// Cleanup our controller
	if (pController)
	{
		delete pController;
	}
}

// Called every frame
void AProjectileActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (pController)
	{
		pController->ProjectileTick(DeltaTime);
	}
	
}

void AProjectileActor::NotifyHit(UPrimitiveComponent* MyComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, OtherActor, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	if (pController)
	{
		pController->HandleOverlap(OtherActor, false);
	}
}

void AProjectileActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (pController)
	{
		pController->HandleOverlap(OtherActor, true);
	}
}

