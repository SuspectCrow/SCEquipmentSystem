// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "USCEquipmentActorInterface.generated.h"

UINTERFACE(BlueprintType)
class UUSCEquipmentActorInterface : public UInterface
{
	GENERATED_BODY()
};

class CROWEQUIPMENTSYSTEM_API IUSCEquipmentActorInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent)
	void OnEquipped(USCEquipmentInstance* Instance);

	UFUNCTION(BlueprintNativeEvent)
	void OnUnequipped();

	UFUNCTION(BlueprintNativeEvent)
	void OnEquipmentActionExecuted(FGameplayTag ActionTag);
};