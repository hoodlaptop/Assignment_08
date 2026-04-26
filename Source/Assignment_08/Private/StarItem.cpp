// Fill out your copyright notice in the Description page of Project Settings.


#include "StarItem.h"

#include "TaskGameState.h"
#include "Components/SphereComponent.h"

AStarItem::AStarItem()
{
	PrimaryActorTick.bCanEverTick = true;

	ItemType = FName("Star");
	StarIndex = 0;
	RotationSpeed = 90.0f;
	RunningTime = 0.0f;
	FloatingAmplitude = 20.0f;
	FloatingSpeed = 2.0f;

	if (CollisionComp)
	{
		CollisionComp->SetSphereRadius(80.0f);
	}
}

void AStarItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FRotator Rotation = GetActorRotation();
	Rotation.Yaw += RotationSpeed * DeltaTime;
	SetActorRotation(Rotation);

	RunningTime += DeltaTime;
	if (InitialLocation.IsZero())
	{
		InitialLocation = GetActorLocation();
	}
	FVector NewLocation = InitialLocation;
	NewLocation.Z += FMath::Sin(RunningTime * FloatingSpeed) * FloatingAmplitude;
	SetActorLocation(NewLocation);
}

void AStarItem::ActivateItem(AActor* Activator)
{
	if (!Activator) return;

	UWorld* World = GetWorld();
	if (!World) return;

	ATaskGameState* GameState = Cast<ATaskGameState>(World->GetGameState());
	if (GameState)
	{
		GameState->OnStarCollected(StarIndex);
	}

	DestroyItem();
}
