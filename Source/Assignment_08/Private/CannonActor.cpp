#include "CannonActor.h"

#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

ACannonActor::ACannonActor()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);

	InteractionComp = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionComp"));
	InteractionComp->SetupAttachment(MeshComp);
	InteractionComp->SetSphereRadius(200.0f);
	InteractionComp->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	InteractionComp->OnComponentBeginOverlap.AddDynamic(this, &ACannonActor::OnBeginOverlap);
	InteractionComp->OnComponentEndOverlap.AddDynamic(this, &ACannonActor::OnEndOverlap);

	BarrelPivot = CreateDefaultSubobject<USceneComponent>(TEXT("BarrelPivot"));
	BarrelPivot->SetupAttachment(MeshComp);
	BarrelPivot->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));

	CannonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("CannonCamera"));
	CannonCamera->SetupAttachment(BarrelPivot);
	CannonCamera->SetRelativeLocation(FVector(-200.0f, 0.0f, 50.0f));
}

void ACannonActor::BeginPlay()
{
	Super::BeginPlay();
	CurrentYaw = GetActorRotation().Yaw;
}

void ACannonActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsOccupied)
	{
		FRotator NewRotation(CurrentPitch, CurrentYaw, 0.0f);
		BarrelPivot->SetWorldRotation(NewRotation);
	}
}

void ACannonActor::EnterCannon(ACharacter* InCharacter)
{
	if (!InCharacter || bIsOccupied) return;

	OccupyingCharacter = InCharacter;
	bIsOccupied = true;

	InCharacter->SetActorHiddenInGame(true);
	InCharacter->SetActorEnableCollision(false);
	if (InCharacter->GetCharacterMovement())
	{
		InCharacter->GetCharacterMovement()->DisableMovement();
	}

	InCharacter->SetActorLocation(GetActorLocation() + FVector(0, 0, 100.0f));

	CurrentYaw = GetActorRotation().Yaw;
	CurrentPitch = 45.0f;
	BarrelPivot->SetWorldRotation(FRotator(CurrentPitch, CurrentYaw, 0.0f));

	if (APlayerController* PC = Cast<APlayerController>(InCharacter->GetController()))
	{
		PC->SetViewTargetWithBlend(this, 0.3f);
	}
}

void ACannonActor::FireCannon()
{
	if (!bIsOccupied || !OccupyingCharacter) return;

	FVector LaunchDir = BarrelPivot->GetForwardVector();
	FVector LaunchVelocity = LaunchDir * LaunchStrength;

	OccupyingCharacter->SetActorHiddenInGame(false);
	OccupyingCharacter->SetActorEnableCollision(true);
	if (OccupyingCharacter->GetCharacterMovement())
	{
		OccupyingCharacter->GetCharacterMovement()->SetMovementMode(MOVE_Falling);
	}

	if (APlayerController* PC = Cast<APlayerController>(OccupyingCharacter->GetController()))
	{
		PC->SetViewTargetWithBlend(OccupyingCharacter, 0.2f);
	}

	OccupyingCharacter->LaunchCharacter(LaunchVelocity, true, true);

	OccupyingCharacter = nullptr;
	bIsOccupied = false;
}

void ACannonActor::AimCannon(FVector2D LookInput)
{
	if (!bIsOccupied) return;

	CurrentYaw += LookInput.X * AimSpeed;
	CurrentPitch = FMath::Clamp(CurrentPitch - LookInput.Y * AimSpeed, MinPitch, MaxPitch);
}

void ACannonActor::OnBeginOverlap(UPrimitiveComponent* OverlapComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		OverlappingPlayer = OtherActor;
	}
}

void ACannonActor::OnEndOverlap(UPrimitiveComponent* OverlapComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor == OverlappingPlayer)
	{
		OverlappingPlayer = nullptr;
	}
}
