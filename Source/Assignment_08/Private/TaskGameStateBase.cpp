#include "TaskGameStateBase.h"

ATaskGameStateBase::ATaskGameStateBase()
{
	Score = 0;
}

int32 ATaskGameStateBase::GetScore() const
{
	return Score;
}

void ATaskGameStateBase::AddScore(int32 Amount)
{
	Score += Amount;
}
