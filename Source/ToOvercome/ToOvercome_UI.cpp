// Fill out your copyright notice in the Description page of Project Settings.


#include "ToOvercome_UI.h"

void UToOvercome_UI::SetFocusedState(bool NewFocusedSate)
{
	if (PlayerIsFocusing == NewFocusedSate)
		return;
	
	PlayerIsFocusing = NewFocusedSate;
	
	OnFocusedStateChange.Broadcast(PlayerIsFocusing);
}
