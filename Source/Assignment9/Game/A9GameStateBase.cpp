#include "../Game/A9GameStateBase.h"

#include "Assignment9/Player/A9PlayerController.h"
#include "Kismet/GameplayStatics.h"

void AA9GameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			AA9PlayerController* A9PC = Cast<AA9PlayerController>(PC);
			if (IsValid(A9PC) == true)
			{
				FString NotificationString = InNameString + TEXT("has Joined the Game.");
				A9PC->PrintChatMessageString(NotificationString);
			}
		}
	}
}

