#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "StarItem.generated.h"

UCLASS()
class ASSIGNMENT_08_API AStarItem : public ABaseItem
{
	GENERATED_BODY()
	
public:
	AStarItem();
	
	virtual void Tick( float DeltaTime ) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Star")
	int32 StarIndex;
	
protected:
	virtual void ActivateItem(AActor* Activator) override;
	
private:
	UPROPERTY(EditAnywhere, Category="Star")
	float RotationSpeed;
	
	FVector InitialLocation;
	float RunningTime;
	
	UPROPERTY(EditAnywhere, Category="Star")
	float FloatingAmplitude;
	UPROPERTY(EditAnywhere, Category="Star")
	float FloatingSpeed;
	
};
