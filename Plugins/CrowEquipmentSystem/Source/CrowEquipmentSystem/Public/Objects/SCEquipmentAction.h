// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "SCEquipmentAction.generated.h"

class USCEquipmentInstance;

UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced)
class CROWEQUIPMENTSYSTEM_API USCEquipmentAction : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * @param OwnerActor The actor that owns the equipment component
	 * @param Instance The active equipment instance invoking this action
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	void OnEquipped(AActor* OwnerActor, USCEquipmentInstance* Instance);

	/**
	 * @param OwnerActor The actor that owns the equipment component
	 * @param Instance The active equipment instance invoking this action
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	void OnUnequipped(AActor* OwnerActor, USCEquipmentInstance* Instance);

	/**
	 * @param OwnerActor The actor that owns the equipment component
	 * @param Instance The active equipment instance invoking this action
	 * @param ActionTag The requested action tag
	 * @return True if this action class handles the given ActionTag and can be executed
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	bool CanExecuteAction(AActor* OwnerActor, USCEquipmentInstance* Instance, FGameplayTag ActionTag) const;
	virtual bool CanExecuteAction_Implementation(AActor* OwnerActor, USCEquipmentInstance* Instance, FGameplayTag ActionTag) const;

	/**
	 * @param OwnerActor The actor that owns the equipment component
	 * @param Instance The active equipment instance invoking this action
	 * @param ActionTag The specific tag that triggered this execution
	 * @param InputActionInstance The payload containing the exact trigger state
	 * @param ActionValue The payload containing the value (digital or axis) of the input
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	bool ExecuteAction(AActor* OwnerActor, USCEquipmentInstance* Instance, FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue);
	virtual bool ExecuteAction_Implementation(AActor* OwnerActor, USCEquipmentInstance* Instance, FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue);
};