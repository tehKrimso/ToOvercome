// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerInputInteractable.h"
#include "PlayerFocus.h"

APlayerInputInteractable::APlayerInputInteractable()
{
	PlayerFocusComp = CreateDefaultSubobject<UPlayerFocus>("PlayerFocus");
}
