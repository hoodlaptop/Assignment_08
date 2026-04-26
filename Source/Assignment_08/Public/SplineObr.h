#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SplineObr.generated.h"

class USphereComponent;
class USplineComponent;

UCLASS()
class ASSIGNMENT_08_API ASplineObr : public AActor
{
	GENERATED_BODY()
	
public:	
	ASplineObr();
	
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spline")
	TObjectPtr<USplineComponent> SplineComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Orb")
	TObjectPtr<USphereComponent> CollisionComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Orb")
	TObjectPtr<UStaticMeshComponent> MeshComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orb")
	float MoveSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orb")
	float Damage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Orb")
	bool bReverseAtEnd;
	
private:
	float CurrentDistance;
	float Direction;
	
	UFUNCTION()
	void OnOrbOverlap(
		UPrimitiveComponent* OverlapCpmp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
		);

};
