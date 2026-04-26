#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DoorBlock.generated.h"

UCLASS()
class ASSIGNMENT_08_API ADoorBlock : public AActor
{
	GENERATED_BODY()
	
public:	
	ADoorBlock();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Door")
	int32 LinckedStarIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Door")
	TObjectPtr<UStaticMeshComponent> MeshComp;
	
	void OpenDoor();
	
protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};
