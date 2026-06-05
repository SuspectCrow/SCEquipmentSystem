// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "SCEquipmentAttachProvider.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class USCEquipmentAttachProvider : public UInterface
{
	GENERATED_BODY()
};

class CROWEQUIPMENTSYSTEM_API ISCEquipmentAttachProvider
{
	GENERATED_BODY()

public:
	/**
	 * @param SlotTag The slot being queried for an attachment point
	 * @return The scene component to which the visual actor should be attached
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SC|Equipment")
	USceneComponent* GetEquipmentAttachComponent(FGameplayTag SlotTag) const;
};