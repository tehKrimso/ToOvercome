// Fill out your copyright notice in the Description page of Project Settings.


#include "ToOvercome_UI.h"

void UToOvercome_UI::SetFocusedState(bool NewFocusedSate)
{
	if (PlayerIsFocusing == NewFocusedSate)
		return;
	
	PlayerIsFocusing = NewFocusedSate;
	
	OnFocusedStateChange.Broadcast(PlayerIsFocusing);
}

void UToOvercome_UI::SetHoldingObjectState(bool NewHoldingSate)
{
	if (PlayerHoldingObject == NewHoldingSate)
		return;
	
	PlayerHoldingObject = NewHoldingSate;
	OnHoldingStateChange.Broadcast(PlayerHoldingObject);
}

void UToOvercome_UI::SetReadyToInteract(bool NewReadyToInteract)
{
	UE_LOG(LogTemp, Display, TEXT("[UToOvercome_UI] SetReadyToInteract state to : %d"), NewReadyToInteract);
	if (PlayerIsReadyToInteract == NewReadyToInteract)
		return;
	
	PlayerIsReadyToInteract = NewReadyToInteract;
	OnReadyToInteractStateChange.Broadcast(PlayerIsReadyToInteract);
}
