#include "../Game/A9GameModeBase.h"

#include "A9GameStateBase.h"
#include "EngineUtils.h"
#include "Assignment9/Player/A9PlayerState.h"

void AA9GameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);
	
	AA9PlayerController* A9PlayerController = Cast<AA9PlayerController>(NewPlayer);
	if (IsValid(A9PlayerController) == true)
	{
		A9PlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
		
		AllPlayerControllers.Add(A9PlayerController);

		AA9PlayerState* A9PS = A9PlayerController->GetPlayerState<AA9PlayerState>();
		if (IsValid(A9PS) == true)
		{
			A9PS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
			
			AA9GameStateBase* A9GameStateBase =  GetGameState<AA9GameStateBase>();
			if (IsValid(A9GameStateBase) == true)
			{
				A9GameStateBase->MulticastRPCBroadcastLoginMessage(A9PS->PlayerNameString);
			}
		}
	}
}

void AA9GameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Error, TEXT("%s"), *SecretNumberString);
}

void AA9GameModeBase::PrintChatMessageString(AA9PlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	int Index = InChatMessageString.Len() - 3;
	FString GuessNumberString = InChatMessageString.RightChop(Index);
	
	if (IsGuessNumberString(InChatMessageString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);
		
		IncreaseGuessCount(InChattingPlayerController);
		
		FString PlayerInfoString = TEXT("");
		AA9PlayerState* A9PS = InChattingPlayerController->GetPlayerState<AA9PlayerState>();
		if (IsValid(A9PS) == true)
		{
			PlayerInfoString = A9PS->GetPlayerInfoString();
		}
		
		FString CombinedMessageString = PlayerInfoString + TEXT(": ") + InChatMessageString + TEXT(" -> ") + JudgeResultString;
       
		for (TActorIterator<AA9PlayerController> It(GetWorld()); It; ++It)
		{
			AA9PlayerController* A9PlayerController = *It;
			if (IsValid(A9PlayerController) == true)
			{
				A9PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}
		int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	else
	{
		FString PlayerInfoString = TEXT("");
		AA9PlayerState* A9PS = InChattingPlayerController->GetPlayerState<AA9PlayerState>();
		if (IsValid(A9PS) == true)
		{
			PlayerInfoString = A9PS->GetPlayerInfoString();
		}
       
		FString CombinedMessageString = PlayerInfoString + TEXT(": ") + InChatMessageString;
       
		for (TActorIterator<AA9PlayerController> It(GetWorld()); It; ++It)
		{
			AA9PlayerController* A9PlayerController = *It;
			if (IsValid(A9PlayerController) == true)
			{
				A9PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}
	}
}

void AA9GameModeBase::IncreaseGuessCount(AA9PlayerController* InChattingPlayerController)
{
	AA9PlayerState* A9PS = InChattingPlayerController->GetPlayerState<AA9PlayerState>();
	if (IsValid(A9PS) == true)
	{
		A9PS->CurrentGuessCount++;
	}
}

void AA9GameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (const auto& A9PlayerController : AllPlayerControllers)
	{
		AA9PlayerState* A9PS = A9PlayerController->GetPlayerState<AA9PlayerState>();
		if (IsValid(A9PS) == true)
		{
			A9PS->CurrentGuessCount = 0;
		}
	}
}

void AA9GameModeBase::JudgeGame(AA9PlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		AA9PlayerState* A9PS = InChattingPlayerController->GetPlayerState<AA9PlayerState>();
		for (const auto& A9PlayerController : AllPlayerControllers)
		{
			if (IsValid(A9PS) == true)
			{
				FString CombinedMessageString = A9PS->PlayerNameString + TEXT(" has won the game.");
				A9PlayerController->NotificationText = FText::FromString(CombinedMessageString);

				ResetGame();
			}
		}
	}
	else
	{
		bool bIsDraw = true;
		for (const auto& A9PlayerController : AllPlayerControllers)
		{
			AA9PlayerState* A9PS = A9PlayerController->GetPlayerState<AA9PlayerState>();
			if (IsValid(A9PS) == true)
			{
				if (A9PS->CurrentGuessCount < A9PS->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (true == bIsDraw)
		{
			for (const auto& A9PlayerController : AllPlayerControllers)
			{
				A9PlayerController->NotificationText = FText::FromString(TEXT("Draw..."));

				ResetGame();
			}
		}
	}
}

FString AA9GameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}
	
	FMath::RandInit(FDateTime::Now().GetTicks());
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });
	
	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool AA9GameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;
	
	do {

		if (InNumberString.Len() != 3)
		{
			break;
		}

		bool bIsUnique = true;
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}
			
			UniqueDigits.Add(C);
		}

		if (bIsUnique == false)
		{
			break;
		}

		bCanPlay = true;
		
	} while (false);	

	return bCanPlay;
}


FString AA9GameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else 
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;				
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}
