// Fill out your copyright notice in the Description page of Project Settings.


#include "VehicleMovementComponent.h"

#include "StateMachine.h"

#include "Components/BoxComponent.h"
#include "Components/PrimitiveComponent.h"

VehicleMovementComponent::VehicleMovementComponent(APawn* i_vehiclePawn) :
	vehiclePawn(i_vehiclePawn)
{
	USceneComponent* root = i_vehiclePawn->GetRootComponent();
	if (root)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Cyan, root->GetName());
	}
	else
	{
		root = vehiclePawn->CreateDefaultSubobject<UBoxComponent>(TEXT("RootComponent"), true);
		UBoxComponent* box = Cast<UBoxComponent>(root);
		box->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		box->SetCollisionObjectType(ECollisionChannel::ECC_PhysicsBody);
		//box->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
		box->SetSimulatePhysics(true);
		box->SetEnableGravity(false);
		box->SetLinearDamping(0);
	}

	physicsComponent = Cast<UPrimitiveComponent>(root);

	m_wheelSpacing = { 60.f, 100.f };

	/*
	wheelArray.Push(new VehicleWheel(FVector(0.5f, 0.3f, -0.5f), { 80.2f, 10.4f }, { 0.5f, 0.2f }));
	wheelArray.Push(new VehicleWheel(FVector(0.5f, -0.3f, -0.5f), { 80.2f, 10.4f }, { 0.5f, 0.2f }));
	wheelArray.Push(new VehicleWheel(FVector(-0.5f, 0.3f, -0.5f), { 80.2f, 10.4f }, { 0.5f, 0.2f }));
	wheelArray.Push(new VehicleWheel(FVector(-0.5f, -0.3f, -0.5f), { 80.2f, 10.4f }, { 0.5f, 0.2f }));

	wheelArray[2]->SetWheelSteer(false);
	wheelArray[3]->SetWheelSteer(false);
	*/

}

VehicleMovementComponent::~VehicleMovementComponent()
{
	wheelArray.Empty();
}

void VehicleMovementComponent::UpdateSteeringAngle(float steerInput, float DeltaTime)
{
	if (!useSmoothSteer)
	{
		currentSteeringAngle = maxSteeringAngle * steerInput;
	}
	else
	{
		float steeringTarget = maxSteeringAngle * steerInput;
		float steerDelta = FMath::Clamp(steeringTarget - currentSteeringAngle, -steerSpeed * DeltaTime, steerSpeed * DeltaTime);
		currentSteeringAngle = currentSteeringAngle + steerDelta;
	}
}

void VehicleMovementComponent::UpdateForces(const float DeltaTime, InputStruct lastInput)
{
	if (!physicsComponent) return;

	lastInput *= 1; // Im doing this to clamp all the values to [-1,1] as its built into the *= operator

	// Temp Basic movement until I can make a more realistic version
	{
		UpdateSteeringAngle(lastInput.steering, DeltaTime);

		FVector localVelocity = vehiclePawn->GetActorTransform().GetRotation().Inverse() * physicsComponent->GetComponentVelocity();
		currentSpeed = localVelocity.X;
		float velocityInput = (accelerationStrength * lastInput.accel);
		float projectedSpeed = DeltaTime * velocityInput + currentSpeed;

		// Cap Max speed this way instead of using drag
		if ((velocityInput < 0 && currentSpeed < -maxSpeed) || (velocityInput > 0 && currentSpeed > maxSpeed))
		{
			velocityInput = 0;
		}

		float currentEngineBrake = std::fabs(lastInput.accel) < 0.001f && std::fabs(lastInput.brake) < 0.001f ? engineBrakeTorque : 0;
		float appliedBrake = std::fmin(DeltaTime * (brakeStrength * lastInput.brake + currentEngineBrake), std::fabs(projectedSpeed));

		// Simple speed calculation
		currentSpeed += (DeltaTime * velocityInput) + (appliedBrake * (projectedSpeed > 0 ? -1 : 1));

		// Update Velocity
		FVector velocity = currentSpeed * vehiclePawn->GetActorForwardVector();
		physicsComponent->SetPhysicsLinearVelocity(velocity);

		// Update Rotational Velocity
		float angSpeed = (currentSpeed / m_wheelSpacing.length) * FMath::Tan(currentSteeringAngle);
		physicsComponent->SetPhysicsAngularVelocityInRadians(FVector(0, 0, angSpeed));

		/*if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Cyan, FString::Printf(TEXT("accelinput %f"), lastInput.accel));
			GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Cyan, FString::Printf(TEXT("speed %f"), currentSpeed));
		}*/
	}

	/*
	// Locks All ebrake wheels
	if (lastInput.eBrake)
	{
		for (VehicleWheel wheel : wheelArray)
		{

		}
	}
	GEngine->AddOnScreenDebugMessage(1, 10, FColor::Cyan, FString::Printf(TEXT("steer %f"), lastInput.steering));
	GEngine->AddOnScreenDebugMessage(0, 10, FColor::Cyan, FString::Printf(TEXT("steerang %f"), currentSteeringAngle));
	UpdateSteeringAngle(lastInput.steering, DeltaTime);

	FVector localVelocity = vehiclePawn->GetActorTransform().GetRotation().Inverse() * physicsComponent->GetComponentVelocity();

	FVector impulseVector{ 0,0,0 };
	FVector torqueVector{ 0,0,0 };

	// This is not a real torque equation but works fine for our purposes
	float engineTorque = accelerationStrength * lastInput.accel;

	// Cap Max speed this way instead of using drag
	if ((engineTorque < 0 && localVelocity.X < -maxSpeed) || (engineTorque > 0 && localVelocity.X > maxSpeed))
	{
		engineTorque = 0;
	}

	// Engine will auto brake if no acceleration or brake input is applied
	float currentEngineBrake = std::fabs(lastInput.accel) < 0.01f && std::fabs(lastInput.brake) < 0.01f ? engineBrakeTorque : 0;

	for (VehicleWheel* wheel : wheelArray)
	{
		// If slipping we dont apply torque as a very basic traction control
		float wheelEngineBrake = (wheel->Slipping() && useTractionControl) ? 0.f : currentEngineBrake;

		// ULTRA BASIC Reverse/Forward Gear
		if (wheel->GetWheelDrive() != 0)
		{
			if ((engineTorque * wheel->GetWheelDrive() < 0 && wheel->GetWheelSpeed() > 0) || (engineTorque * wheel->GetWheelDrive() > 0 && wheel->GetWheelSpeed() < 0))
			{
				wheel->SetWheelSpeed(0);
			}
		}
		else // No engine brake on non-drive wheels
		{
			wheelEngineBrake = 0;
		}

		FVector wheelOffset = wheel->GetRestLocalOffset();

		wheel->SetTurnAngle(currentSteeringAngle * wheel->GetWheelSteer());

		// TODO: Integrate contact points
		//wheel->UpdateContacts();

		// This is the speed of the wheel's center of mass in the world
		// Calculated by car velocity rotated into local space PLUS the additional local velocity from the car's rotational movement
		// Assumes wheels point forward (wheels handle their own turn angles)
		FVector localWheelVelocity = localVelocity + wheelOffset.Cross(physicsComponent->GetPhysicsAngularVelocityInRadians());

		// Calculate Brake Torque on this wheel
		// Based on Wheel's angular velocity and engine torque
		float projectedAngularWheelSpeed = ((wheel->GetWheelSpeed() / wheel->GetRadius()) + wheel->GetWheelDrive() * engineTorque);
		float brakeTorque = std::fmin((brakeStrength * lastInput.brake) + wheelEngineBrake, std::fabs(projectedAngularWheelSpeed));
		brakeTorque *= (projectedAngularWheelSpeed) > 0 ? -1 : 1;
		float appliedTorque = (brakeTorque + wheel->GetWheelDrive() * engineTorque) * DeltaTime;

		FVector worldImpulse = vehiclePawn->GetActorTransform().GetRotation() * wheel->GetLocalImpulse(DeltaTime, appliedTorque, localWheelVelocity);
		FVector wheelWorldLocation = vehiclePawn->GetActorLocation() + vehiclePawn->GetActorTransform().GetRotation() * wheel->GetRestLocalOffset();
		wheelWorldLocation.Z = vehiclePawn->GetActorLocation().Z; // Dont flip or float
		// Update Velocity
		physicsComponent->AddVelocityChangeImpulseAtLocation(worldImpulse, wheelWorldLocation);
		GEngine->AddOnScreenDebugMessage(1, 10, FColor::Cyan, FString::Printf(TEXT("slip %i"), (int)wheel->Slipping()));
	}

	GEngine->AddOnScreenDebugMessage(2, 10, FColor::Cyan, FString::Printf(TEXT("speed %f"), physicsComponent->GetComponentVelocity().Length()));*/
}

void VehicleMovementComponent::GetCurrentMovementData(VehicleMovementData& o_data)
{
	o_data.position = vehiclePawn->GetActorLocation();
	o_data.rotation = vehiclePawn->GetActorRotation().Quaternion();
	o_data.velocity = physicsComponent->GetPhysicsLinearVelocity();
	o_data.angularVelocity = physicsComponent->GetPhysicsAngularVelocityInRadians();

	o_data.steerAngle = currentSteeringAngle;
}

void VehicleMovementComponent::ApplyMovementData(VehicleMovementData& i_data)
{
	vehiclePawn->SetActorLocationAndRotation(i_data.position, i_data.rotation);
	physicsComponent->SetPhysicsLinearVelocity(i_data.velocity);
	physicsComponent->SetPhysicsAngularVelocityInRadians(i_data.angularVelocity);

	currentSteeringAngle = i_data.steerAngle;
}
