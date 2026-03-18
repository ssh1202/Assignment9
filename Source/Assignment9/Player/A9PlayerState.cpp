#include "../Player/A9PlayerState.h"

#include "Net/UnrealNetwork.h"

AA9PlayerState::AA9PlayerState()
	: PlayerNameString(TEXT("None")), CurrentGuessCount(0), MaxGuessCount(3)
{
	bReplicates = true;
}

void AA9PlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, PlayerNameString);
	DOREPLIFETIME(ThisClass, CurrentGuessCount);
}

FString AA9PlayerState::GetPlayerInfoString()
{
	FString PlayerInfoString = PlayerNameString + TEXT("(") + FString::FromInt(CurrentGuessCount) + TEXT("/") + FString::FromInt(MaxGuessCount) + TEXT(")");
	return PlayerInfoString;
}