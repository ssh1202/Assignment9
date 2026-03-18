#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "A9PlayerController.generated.h"

class UA9ChatInput;
class UUserWidget;

UCLASS()
class ASSIGNMENT9_API AA9PlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AA9PlayerController();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	void SetChatMessageString(const FString& InChatMessageString);
	void PrintChatMessageString(const FString& InChatMessageString);
	
	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);
	
	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);
	
	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UA9ChatInput>ChatInputWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UA9ChatInput> ChatInputWidgetInstance;
	
	FString ChatMessageString;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance;
};
