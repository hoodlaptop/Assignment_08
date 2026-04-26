#pragma once

#include "CoreMinimal.h"
#include "ItemSpawnRow.h"
#include "GameFramework/Actor.h"
#include "SpawnVolume.generated.h"

class UBoxComponent;

UCLASS()
class ASSIGNMENT_08_API ASpawnVolume : public AActor
{
	GENERATED_BODY()

public:
	ASpawnVolume();

	UFUNCTION(BlueprintCallable, Category="Spawning")
	AActor* SpawnRandomItem();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawning|Component")
	TObjectPtr<USceneComponent> SceneComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawning|Component")
	TObjectPtr<UBoxComponent> SpawningBoxComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Spawning|Data")
	TObjectPtr<UDataTable> ItemDataTable;

	UFUNCTION(BlueprintCallable, Category="Spawning")
	FVector GetRandomPointInVolume() const;

	UFUNCTION(BlueprintCallable, Category="Spawning")
	AActor* SpawnItem(TSubclassOf<AActor> ItemClass);

public:
	virtual void Tick(float DeltaTime) override;

private:
	FItemSpawnRow* GetRandomItem() const;
};
