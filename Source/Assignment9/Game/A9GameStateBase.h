#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "A9GameStateBase.generated.h"

UCLASS()
class ASSIGNMENT9_API AA9GameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(const FString& InNameString = FString(TEXT("XXXX")));
};
