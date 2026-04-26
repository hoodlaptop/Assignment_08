#include "SplineObr.h"

#include "Components/SphereComponent.h"
#include "Components/SplineComponent.h"
#include "Kismet/GameplayStatics.h"

ASplineObr::ASplineObr()
{
	PrimaryActorTick.bCanEverTick = true;

	SplineComp = CreateDefaultSubobject<USplineComponent>("SplineComp");
	SetRootComponent(SplineComp);

	CollisionComp = CreateDefaultSubobject<USphereComponent>("CollisionComp");
	CollisionComp->SetSphereRadius(50.0f);
	CollisionComp->SetCollisionProfileName("OverlapAllDynamic");
	CollisionComp->SetupAttachment(SplineComp);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("MeshComp");
	MeshComp->SetupAttachment(CollisionComp);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	MoveSpeed = 200.0f;
	Damage = 1.0f;
	bReverseAtEnd = true;

	CurrentDistance = 0.0f;
	Direction = 1.0f;

	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &ASplineObr::OnOrbOverlap);
}

void ASplineObr::BeginPlay()
{
	Super::BeginPlay();

	FVector StartLocation = SplineComp->GetLocationAtDistanceAlongSpline(0.0f, ESplineCoordinateSpace::World);
	CollisionComp->SetWorldLocation(StartLocation);
}

void ASplineObr::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	float SplineLength = SplineComp->GetSplineLength();
	
	CurrentDistance += MoveSpeed * Direction * DeltaTime;

	if (bReverseAtEnd)
	{
		if (CurrentDistance >= SplineLength)
		{
			CurrentDistance = SplineLength;
			Direction = -1.0f;
		}
		else if (CurrentDistance <= 0.0f)
		{
			CurrentDistance = 0.0f;
			Direction = 1.0f;
		}
	}
	else
	{
		if (CurrentDistance >= SplineLength)
		{
			CurrentDistance -= SplineLength;
		}
	}
	
	FVector NewLocation = SplineComp->GetLocationAtDistanceAlongSpline(CurrentDistance, ESplineCoordinateSpace::World);
	CollisionComp->SetWorldLocation(NewLocation);
	
}

void ASplineObr::OnOrbOverlap(UPrimitiveComponent* OverlapCpmp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                              int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		UGameplayStatics::ApplyDamage(
			OtherActor,
			Damage,
			nullptr,
			this,
			UDamageType::StaticClass());
	}
}


