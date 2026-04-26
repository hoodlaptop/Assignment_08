#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TaskGameStateBase.generated.h"

UCLASS()
class ASSIGNMENT_08_API ATaskGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	ATaskGameStateBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Score")
	int32 Score;

	UFUNCTION(BlueprintPure, Category="Score")
	int32 GetScore() const;

	UFUNCTION(BlueprintCallable, Category="Score")
	void AddScore(int32 Amount);
};
