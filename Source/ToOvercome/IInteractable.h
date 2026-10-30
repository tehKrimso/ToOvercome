#pragma once

#include "IInteractable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class IInteractable
{
	GENERATED_BODY()
	
public:
	virtual void OnStartFocusing();
	virtual void OnEndFocusing();
	virtual void OnInteractionStart() = 0;
	virtual void OnInteractionEnd() = 0;
};
