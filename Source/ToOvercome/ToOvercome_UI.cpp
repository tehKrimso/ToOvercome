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

	if (PlayerIsReadyToInteract == NewReadyToInteract)
		return;
	
	UE_LOG(LogTemp, Warning, TEXT("[UToOvercome_UI] OnReadyToInteractStateChange broadcasting : %d"), NewReadyToInteract);
	PlayerIsReadyToInteract = NewReadyToInteract;
	OnReadyToInteractStateChange.Broadcast(PlayerIsReadyToInteract);
}
