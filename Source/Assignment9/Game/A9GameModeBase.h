#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "../Player/A9PlayerController.h"
#include "A9GameModeBase.generated.h"


UCLASS()
class ASSIGNMENT9_API AA9GameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void OnPostLogin(AController* NewPlayer) override;
	virtual void BeginPlay() override;
	
	void PrintChatMessageString(AA9PlayerController* InChattingPlayerController, const FString& InChatMessageString);
	void IncreaseGuessCount(AA9PlayerController* InChattingPlayerController);
	void ResetGame();
	void JudgeGame(AA9PlayerController* InChattingPlayerController, int InStrikeCount);

	
	bool IsGuessNumberString(const FString& InNumberString);
	
	FString GenerateSecretNumber();
	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);
	
	protected:
	FString SecretNumberString;
	
	TArray<TObjectPtr<AA9PlayerController>> AllPlayerControllers;
};
