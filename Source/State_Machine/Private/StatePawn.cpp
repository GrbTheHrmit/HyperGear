// Fill out your copyright notice in the Description page of Project Settings.


#include "StatePawn.h"

#include "PawnController.h"

#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/BoxComponent.h"

#include "Kismet/GameplayStatics.h"

AStatePawn::AStatePawn()
{
	myController = new CarController(this);
}

// Called when the game starts or when spawned
void AStatePawn::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(0, 0, 80));

	// Spawn and setup camera
	/* {
		FVector CameraSpawnLocation = FVector(-600, 0, 400.f);
		FRotator CameraSpawnRotation = FRotator(-20.f, 0.f, 0.f);

		SetActorLocation(FVector(0,0,80));

		ACameraActor* camera = GetWorld()->SpawnActor<ACameraActor>(CameraSpawnLocation, CameraSpawnRotation);
		if (camera)
		{
			camera->GetCameraComponent()->bConstrainAspectRatio = false;

			APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0); // Player 0
			if (PlayerController)
			{
				if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Cyan, FString::Printf(TEXT("creating camera")));
				// Set the spawned camera as the player's view
				PlayerController->SetViewTargetWithBlend(camera, 1.0f);

				PlayerController->bShowMouseCursor = false;
				PlayerController->bEnableClickEvents = true;

			}
		}
	}*/

	

}

// Called to bind functionality to input
void AStatePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	//PlayerInputComponent->BindAction("MoveUp", IE_Pressed, this, &AStatePawn::MoveUp);
	//PlayerInputComponent->BindAction("MoveDown", IE_Pressed, this, &AStatePawn::MoveDown);
	//PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &AStatePawn::Jump);

	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &AStatePawn::PressFire);
	PlayerInputComponent->BindAction("Fire", IE_Released, this, &AStatePawn::ReleaseFire);

	PlayerInputComponent->BindAction("Revive", IE_Pressed, this, &AStatePawn::TriggerRevive);

	PlayerInputComponent->BindAxis("Accelerate", this, &AStatePawn::Accelerate);
	PlayerInputComponent->BindAxis("Steer", this, &AStatePawn::Steer);
	PlayerInputComponent->BindAxis("Brake", this, &AStatePawn::Brake);

	PlayerInputComponent->BindAction("Rewind", IE_Pressed, this, &AStatePawn::StartRewind);
	PlayerInputComponent->BindAction("Rewind", IE_Released, this, &AStatePawn::EndRewind);
}

void AStatePawn::PressFire()
{
	FireWeapon(0);
}

void AStatePawn::ReleaseFire()
{
	ReleaseFireWeapon(0);
}

void AStatePawn::TriggerRevive()
{
	TArray<AActor*> pawnArray;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AControlledPawn::StaticClass(), pawnArray);
	for (AActor* actor : pawnArray)
	{
		AControlledPawn* pawn = Cast<AControlledPawn>(actor);
		if (pawn && pawn != this)
		{
			pawn->Revive();
		}
	}
}

void AStatePawn::Accelerate(float value)
{
	inputs.accel = value;
}

void AStatePawn::Steer(float value)
{
	inputs.steering = value;
}

void AStatePawn::Brake(float value)
{
	inputs.brake = value;
}
