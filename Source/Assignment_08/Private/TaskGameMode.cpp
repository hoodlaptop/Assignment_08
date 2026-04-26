#include "TaskGameMode.h"

#include "TaskCharacter.h"
#include "TaskGameStateBase.h"
#include "TaskPlayerController.h"

ATaskGameMode::ATaskGameMode()
{
	DefaultPawnClass = ATaskCharacter::StaticClass();
	PlayerControllerClass = ATaskPlayerController::StaticClass();

	GameStateClass = ATaskGameStateBase::StaticClass();
}
