#include "../Player/A9PlayerController.h"

#include "A9PlayerState.h"
#include "EngineUtils.h"
#include "Assignment9/Game/A9GameModeBase.h"
#include "Assignment9/UI/A9ChatInput.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"

AA9PlayerController::AA9PlayerController()
{
	bReplicates = true;
}

void AA9PlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (IsLocalController() == true)
	{
		FInputModeUIOnly InputModeUIOnly;
		SetInputMode(InputModeUIOnly);
		bShowMouseCursor = true;
	
		if (IsValid(ChatInputWidgetClass))
		{
			if (IsLocalController() == true)
			{
				ChatInputWidgetInstance = CreateWidget<UA9ChatInput>(this, ChatInputWidgetClass);
				if (IsValid(ChatInputWidgetInstance))
				{
					ChatInputWidgetInstance->AddToViewport();
				}
			}
		}
		if (IsValid(NotificationTextWidgetClass) == true)
		{
			NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
			if (IsValid(NotificationTextWidgetInstance) == true)
			{
				NotificationTextWidgetInstance->AddToViewport();
			}
		}
	}
}

void AA9PlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, NotificationText);
}

void AA9PlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	if (IsLocalController() == true)
	{
		ServerRPCPrintChatMessageString(InChatMessageString);
	}
}

void AA9PlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	UKismetSystemLibrary::PrintString(this, InChatMessageString, true, true, FLinearColor::Green, 5.0f);
}

void AA9PlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void AA9PlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		AA9GameModeBase* A9GM = Cast<AA9GameModeBase>(GM);
		if (IsValid(A9GM) == true)
		{
			A9GM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}
