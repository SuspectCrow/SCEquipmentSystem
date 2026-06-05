// Copyright (c) 2026 SuspectCrow. All rights reserved.

#include "Objects/SCEquipmentAction.h"
#include "GameplayTagContainer.h"

void USCEquipmentAction::OnEquipped_Implementation(AActor* OwnerActor, USCEquipmentInstance* Instance)
{
}

void USCEquipmentAction::OnUnequipped_Implementation(AActor* OwnerActor, USCEquipmentInstance* Instance)
{
}

bool USCEquipmentAction::CanExecuteAction_Implementation(AActor* OwnerActor, USCEquipmentInstance* Instance, FGameplayTag ActionTag) const
{
	return true;
}

bool USCEquipmentAction::ExecuteAction_Implementation(AActor* OwnerActor, USCEquipmentInstance* Instance, FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue)
{
	return true;
}