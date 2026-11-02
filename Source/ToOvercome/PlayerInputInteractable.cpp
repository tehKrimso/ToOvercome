// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerInputInteractable.h"
#include "PlayerFocus.h"

APlayerInputInteractable::APlayerInputInteractable()
{
	PlayerFocusComp = CreateDefaultSubobject<UPlayerFocus>("PlayerFocus");
}

void APlayerInputInteractable::Grab(USceneComponent* AttachmentPoint)
{
	Root->SetSimulatePhysics(false);
	AttachToComponent(AttachmentPoint, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}

void APlayerInputInteractable::Drop()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Root->SetSimulatePhysics(true);
}

void APlayerInputInteractable::ThrowWithImpulse(FVector Impulse)
{
	UE_LOG(LogTemp, Warning, TEXT("ThrowWithImpulse"));
	Root->AddImpulse(Impulse);
}
