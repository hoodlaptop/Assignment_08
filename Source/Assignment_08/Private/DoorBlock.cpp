#include "DoorBlock.h"

ADoorBlock::ADoorBlock()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("MeshComp");
	SetRootComponent(MeshComp);
	MeshComp->SetCollisionProfileName(TEXT("BlcokAllDynamic"));
	
	LinckedStarIndex = 0;
}

void ADoorBlock::OpenDoor()
{
	Destroy();
}

void ADoorBlock::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADoorBlock::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

