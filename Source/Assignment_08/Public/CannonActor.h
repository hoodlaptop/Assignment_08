#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CannonActor.generated.h"

class USphereComponent;
class UCameraComponent;

UCLASS()
class ASSIGNMENT_08_API ACannonActor : public AActor
{
	GENERATED_BODY()

public:
	ACannonActor();

	void EnterCannon(ACharacter* InCharacter);
	void FireCannon();
	void AimCannon(FVector2D LookInput);

	bool IsOccupied() const { return bIsOccupied; }
	AActor* GetOverlappingPlayer() const { return OverlappingPlayer; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cannon")
	TObjectPtr<UStaticMeshComponent> MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cannon")
	TObjectPtr<USphereComponent> InteractionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cannon")
	TObjectPtr<USceneComponent> BarrelPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Cannon")
	TObjectPtr<UCameraComponent> CannonCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cannon")
	float LaunchStrength = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cannon")
	float AimSpeed = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cannon")
	float MinPitch = -10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cannon")
	float MaxPitch = 80.0f;

	UFUNCTION()
	void OnBeginOverlap(
		UPrimitiveComponent* OverlapComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
	UFUNCTION()
	void OnEndOverlap(
		UPrimitiveComponent* OverlapComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

private:
	UPROPERTY()
	TObjectPtr<AActor> OverlappingPlayer;

	UPROPERTY()
	TObjectPtr<ACharacter> OccupyingCharacter;

	bool bIsOccupied = false;
	float CurrentYaw = 0.0f;
	float CurrentPitch = 45.0f;
};
