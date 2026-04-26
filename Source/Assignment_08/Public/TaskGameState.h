#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "TaskGameState.generated.h"

class AStarItem;

UCLASS()
class ASSIGNMENT_08_API ATaskGameState : public AGameState
{
	GENERATED_BODY()

public:
	ATaskGameState();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category="Score")
	int32 GetScore() const;
	UFUNCTION(BlueprintCallable, Category="Score")
	void AddScore(int32 Amount);
	UFUNCTION(BlueprintCallable, Category="Level")
	void OnGameOver();

	UFUNCTION(BlueprintCallable)
	void OnStarCollected(int32 StarIndex);
	UFUNCTION(BlueprintCallable)
	void SpawnNextStar();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Star")
	int32 CollectedStarCount;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Star")
	int32 MaxStars;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Star")
	TArray<FVector> StarSpawnLocations;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Star")
	TSubclassOf<AStarItem> StarItemClass;

	void StartLevel();
	void OnCoinCollected();
	void EndLevel();
	void UpdateHUD();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Score")
	int32 Score;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Coin")
	int32 SpawnedCoinCount;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Coin")
	int32 CollectedCoinCount;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Level")
	float LevelElapsedTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Level")
	int32 CurrentLevelIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Level")
	int MaxLevels;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Level")
	TArray<FName> LevelMapNames;

	FTimerHandle HUDUpdateTimerHandle;
};
