// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "InputDefinitions.h"

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ControlledPawn.generated.h"

class PawnController;
struct InputStruct;

UCLASS()
class STATE_MACHINE_API AControlledPawn : public APawn
{
	GENERATED_BODY()
	
public:
	// Sets default values for this pawn's properties
	AControlledPawn();
	virtual ~AControlledPawn();

	PawnController* GetPawnController() { return myController; }

	//
	// TEMP STUFF
	UObject* myBP;
	UFunction* BPOverheat = nullptr;

	UPROPERTY(BluePrintReadOnly)
	float overheadPercent = 0.f;

	UPROPERTY(BluePrintReadOnly)
	bool hasExploded = false;

	void SetOverheatPercent(float percent);
	void Explode();
	void UnExplode();
	// ----------------
	//

	void FireWeapon(int idx);
	void ReleaseFireWeapon(int idx);
	void Revive();

	void StartRewind();
	void EndRewind();

protected:
	PawnController* myController = nullptr;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	InputStruct inputs;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;



};
