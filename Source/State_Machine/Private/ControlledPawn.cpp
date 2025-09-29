// Fill out your copyright notice in the Description page of Project Settings.


#include "ControlledPawn.h"

#include "PawnController.h"

// Sets default values
AControlledPawn::AControlledPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

AControlledPawn::~AControlledPawn()
{
	if (myController)
	{
		delete myController;
	}
}

// Called when the game starts or when spawned
void AControlledPawn::BeginPlay()
{
	Super::BeginPlay();
	
	myBP = Cast<UObject>(this);

	if (myBP)
	{
		BPOverheat = myBP->FindFunction(TEXT("Overheat"));
	}
}

// Called every frame
void AControlledPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	// Hacked in jump logic
	/*if (jumping)
	{
		height += DeltaTime * 150;
		if (height > jumpHeight)
		{
			jumping = false;
		}
	}
	else if (height > 0)
	{
		height -= DeltaTime * 150;
	}*/

	//GEngine->AddOnScreenDebugMessage(2, 10, FColor::Cyan, FString::Printf(TEXT("Speed: %f"), speed));
	//GEngine->AddOnScreenDebugMessage(3, 10, FColor::Green, FString::Printf(TEXT("Height: %f"), height));

	myController->ProcessNewInput(inputs);
	myController->TickController(DeltaTime);
}

// Called to bind functionality to input
void AControlledPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AControlledPawn::SetOverheatPercent(float percent)
{
	overheadPercent = percent;

	// update color
	if (myBP && BPOverheat)
	{
		myBP->ProcessEvent(BPOverheat, nullptr);
	}
}

void AControlledPawn::Explode()
{
	hasExploded = true;

	// update color
	if (myBP && BPOverheat)
	{
		myBP->ProcessEvent(BPOverheat, nullptr);
	}
}

void AControlledPawn::UnExplode()
{
	hasExploded = false;
	overheadPercent = 0;

	// update color
	if (myBP && BPOverheat)
	{
		myBP->ProcessEvent(BPOverheat, nullptr);
	}
}

void AControlledPawn::FireWeapon(int idx)
{
	myController->FireWeapon(idx);
}

void AControlledPawn::ReleaseFireWeapon(int idx)
{
	myController->ReleaseFireWeapon(idx);
}

void AControlledPawn::Revive()
{
	myController->Revive();
}

void AControlledPawn::StartRewind()
{
	myController->StartRewind();
}

void AControlledPawn::EndRewind()
{
	myController->EndRewind();
}
