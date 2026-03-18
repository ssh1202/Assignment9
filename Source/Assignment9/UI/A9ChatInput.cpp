#include "../UI/A9ChatInput.h"

#include "EditorCategoryUtils.h"
#include "Assignment9/Player/A9PlayerController.h"
#include "Components/EditableTextBox.h"


void UA9ChatInput::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (EditableTextBox_ChatInput&& !EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted))
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::UA9ChatInput::OnChatInputTextCommitted);
	}
}

void UA9ChatInput::NativeDestruct()
{
	Super::NativeDestruct();
	
	if (EditableTextBox_ChatInput && EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted))
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
		
}

void UA9ChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (OwningPlayerController)
		{
			AA9PlayerController* OwningA9PlayerController = Cast<AA9PlayerController>(OwningPlayerController);
			if (OwningA9PlayerController)
			{
				OwningA9PlayerController->SetChatMessageString(Text.ToString());
				
				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}
