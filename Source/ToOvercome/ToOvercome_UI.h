// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ToOvercome_UI.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFocusedStateChange, bool, IsFocused);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHoldingObjectStateChange, bool, IsHoldingObject);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnReadyToInteractStateChange, bool, IsReadyToInteract);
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
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool PlayerIsReadyToInteract;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool PlayerHoldingObject;

public:
	
	UPROPERTY(BlueprintAssignable, Category = "ToOvercome UI")
	FOnFocusedStateChange OnFocusedStateChange;
	
	UPROPERTY(BlueprintAssignable, Category = "ToOvercome UI")
    FOnHoldingObjectStateChange OnHoldingStateChange;
	
	UPROPERTY(BlueprintAssignable, Category = "ToOvercome UI")
	FOnReadyToInteractStateChange OnReadyToInteractStateChange;
	
	
	
	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly)
	class APlayerInputInteractable* HoldingObject; 
	
	void SetFocusedState(bool NewFocusedSate);
	void SetHoldingObjectState(bool NewHoldingSate);
	void SetReadyToInteract(bool NewReadyToInteract);
};
