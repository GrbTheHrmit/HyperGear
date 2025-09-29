// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "WeaponDefinitions.h"
#include "ProjectileActor.h"

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileBPHolder.generated.h"

USTRUCT(BlueprintType)
struct FProjectilePairing
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TEnumAsByte<EProjectileVisual> type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AProjectileActor> bpClass;
};

UCLASS()
class STATE_MACHINE_API AProjectileBPHolder : public AActor
{
	GENERATED_BODY()
	
public:
	// Sets default values for this actor's properties
	AProjectileBPHolder();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FProjectilePairing> pairingList;

};
