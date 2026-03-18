#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "A9PlayerState.generated.h"

UCLASS()
class ASSIGNMENT9_API AA9PlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	AA9PlayerState();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
public:
	UPROPERTY(Replicated)
	FString PlayerNameString;
	
	UPROPERTY(Replicated)
	int32 CurrentGuessCount;
	
	int32 MaxGuessCount;
	
	FString GetPlayerInfoString();
};
