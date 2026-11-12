// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ToOvercome_UI.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFocusedStateChange, bool, IsFocused);
/**
 * 
 */
UCLASS()
class TOOVERCOME_API UToOvercome_UI : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool PlayerIsFocusing;

public:
	
	UPROPERTY(BlueprintAssignable, Category = "ToOvercome UI")
	FOnFocusedStateChange OnFocusedStateChange;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	bool PlayerHoldingObject;
	
	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly)
	class APlayerInputInteractable* HoldingObject; 
	
	void SetFocusedState(bool NewFocusedSate);
	
};
