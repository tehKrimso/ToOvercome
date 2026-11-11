// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerFocus.h"

// Sets default values for this component's properties
UPlayerFocus::UPlayerFocus()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPlayerFocus::BeginPlay()
{
	Super::BeginPlay();
	
	SetActive(true);
	// ...
	
}


// Called every frame
void UPlayerFocus::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPlayerFocus::OnStartFocusing()
{
	if (!IsActive())
	{
		return;
	}
	
	UE_LOG(LogTemp, Display, TEXT("Start Focusing on : %s"), *GetOwner()->GetActorNameOrLabel());
	IsFocusedOn = true;
}

void UPlayerFocus::OnEndFocusing()
{
	UE_LOG(LogTemp, Display, TEXT("End Focusing on : %s"), *GetOwner()->GetActorNameOrLabel());
	IsFocusedOn = false;
}

	

void UPlayerFocus::SetIsFocusingAllowed(bool NewIsFocusingAllowed)
{
	// IsFocusingAllowed = NewIsFocusingAllowed;
	// if (!IsFocusingAllowed)
	// 	OnEndFocusing();
}

void UPlayerFocus::SetActive(bool bNewActive, bool bReset)
{
	Super::SetActive(bNewActive, bReset);
	OnEndFocusing();
}

