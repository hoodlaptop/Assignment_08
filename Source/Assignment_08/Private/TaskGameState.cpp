#include "TaskGameState.h"

#include "DoorBlock.h"
#include "SpawnVolume.h"
#include "StarItem.h"
#include "TaskGameInstance.h"
#include "TaskPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

ATaskGameState::ATaskGameState()
{
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	LevelElapsedTime = 0.0f;
	CurrentLevelIndex = 0;
	MaxLevels = 3;
}

void ATaskGameState::BeginPlay()
{
	Super::BeginPlay();

	UpdateHUD();
	StartLevel();

	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&ATaskGameState::UpdateHUD,
		0.1f,
		true);
}

int32 ATaskGameState::GetScore() const
{
	return Score;
}

void ATaskGameState::AddScore(int32 Amount)
{
	Score += Amount;

	if (UTaskGameInstance* TaskGameInstance = Cast<UTaskGameInstance>(GetGameInstance()))
	{
		TaskGameInstance->AddToScore(Amount);
	}

	UE_LOG(LogTemp, Warning, TEXT("Score: %d"), Score);
}

void ATaskGameState::OnGameOver()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ATaskPlayerController* TaskPlayerController = Cast<ATaskPlayerController>(PlayerController))
		{
			TaskPlayerController->SetPause(true);
			TaskPlayerController->ShowMainMenu(true);
		}
	}
}

void ATaskGameState::OnStarCollected(int32 StarIndex)
{
	CollectedStarCount++;

	UE_LOG(LogTemp, Warning, TEXT("Star Collected! (%d / %d)"), CollectedStarCount, MaxStars);

	TArray<AActor*> FoundDoors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADoorBlock::StaticClass(), FoundDoors);
	for (AActor* Door : FoundDoors)
	{
		ADoorBlock* DoorBlock = Cast<ADoorBlock>(Door);
		if (DoorBlock && DoorBlock->LinckedStarIndex == StarIndex)
		{
			DoorBlock->OpenDoor();
		}
	}
	
	if (CollectedStarCount >= MaxStars)
	{
		UE_LOG(LogTemp, Warning, TEXT("All Stars Collected! Moving to next stage."));
		EndLevel();
	}
	else
	{
		SpawnNextStar();
	}
}

void ATaskGameState::SpawnNextStar()
{
	UWorld* World = GetWorld();
	if (!World || !StarItemClass) return;

	if (!StarSpawnLocations.IsValidIndex(CollectedStarCount))
	{
		UE_LOG(LogTemp, Error, TEXT("StarSpawnLocations[%d] not set!"), CollectedStarCount);
		return;
	}

	FVector SpawnLocation = StarSpawnLocations[CollectedStarCount];

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AStarItem* NewStar = World->SpawnActor<AStarItem>(StarItemClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
	if (NewStar)
	{
		NewStar->StarIndex = CollectedStarCount;
		UE_LOG(LogTemp, Warning, TEXT("Star %d spawned at %s"), CollectedStarCount, *SpawnLocation.ToString());
	}
}

void ATaskGameState::StartLevel()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ATaskPlayerController* TaskPlayerController = Cast<ATaskPlayerController>(PlayerController))
		{
			TaskPlayerController->ShowGameHUD();
		}
	}

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UTaskGameInstance* TaskGameInstance = Cast<UTaskGameInstance>(GameInstance);
		if (TaskGameInstance)
		{
			CurrentLevelIndex = TaskGameInstance->CurrentLevelIndex;
		}
	}

	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	LevelElapsedTime = 0.0f;

	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	const int32 ItemToSpawn = 40;

	for (int32 i = 0; i < ItemToSpawn; ++i)
	{
		if (FoundVolumes.Num() > 0)
		{
			if (ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]))
			{
				AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();

				if (SpawnedActor && SpawnedActor->IsA(AActor::StaticClass()))
				{
					SpawnedCoinCount++;
				}
			}
		}
	}

	UpdateHUD();

	UE_LOG(LogTemp, Warning, TEXT("Level %d Start!, Spawned %d coin"), CurrentLevelIndex + 1, SpawnedCoinCount);

	CollectedStarCount = 0;
	MaxStars = 3;

	SpawnNextStar();
}

void ATaskGameState::OnCoinCollected()
{
	CollectedCoinCount++;

	UE_LOG(LogTemp, Warning, TEXT("Coin Colledcted: %d/ %d"), CollectedCoinCount, SpawnedCoinCount)

	if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
	{
		EndLevel();
	}
}

void ATaskGameState::EndLevel()
{
	CurrentLevelIndex++;

	if (CurrentLevelIndex >= MaxLevels)
	{
		OnGameOver();
		return;
	}

	if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
	{
		UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
	}
	else
	{
		OnGameOver();
	}
}

void ATaskGameState::UpdateHUD()
{
	LevelElapsedTime += 0.1f;

	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		ATaskPlayerController* TaskPlayerController = Cast<ATaskPlayerController>(PlayerController);

		if (UUserWidget* HUDWidget = TaskPlayerController->GetHUDWidget())
		{
			if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Time"))))
			{
				TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time : %.1f"), LevelElapsedTime)));
			}

			if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
			{
				if (UGameInstance* GameInstance = GetGameInstance())
				{
					if (UTaskGameInstance* TaskGameInstance = Cast<UTaskGameInstance>(GameInstance))
					{
						ScoreText->SetText(
							FText::FromString(FString::Printf(TEXT("Score : %d"), TaskGameInstance->TotalScore)));
					}
				}
			}

			if (UTextBlock* StageIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Stage"))))
			{
				StageIndexText->SetText(FText::FromString(FString::Printf(TEXT("Stage : %d"), CurrentLevelIndex + 1)));
			}
		}
	}
}
