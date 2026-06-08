// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameplayTagContainer.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "SCEquipmentInstance.generated.h"

class USCEquipmentComponent;
class USCEquipmentDefinition;
class USCEquipmentAction;

UCLASS(BlueprintType, Blueprintable)
class CROWEQUIPMENTSYSTEM_API USCEquipmentInstance : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * @param InOwner The component managing this instance
	 * @param InDefinition The data asset defining this equipment's properties
	 */
	virtual void Initialize(USCEquipmentComponent* InOwner, USCEquipmentDefinition* InDefinition, UObject* InPayload = nullptr);

	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	void Equip();
	virtual void Equip_Implementation();

	UFUNCTION(BlueprintNativeEvent , Category = "SC|Equipment")
	void Unequip();
	virtual void Unequip_Implementation();
	
	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	bool ExecuteAction(FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue);
	virtual bool ExecuteAction_Implementation(FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue);
	
	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	void OnEquipped();
	virtual void OnEquipped_Implementation();

	UFUNCTION(BlueprintNativeEvent, Category = "SC|Equipment")
	void OnUnequipped();
	virtual void OnUnequipped_Implementation();

	/**
	 * @return The definition asset associated with this instance
	 */
	UFUNCTION(BlueprintPure, Category = "SC|Equipment")
	USCEquipmentDefinition* GetDefinition() const;
	
	UFUNCTION(BlueprintPure, Category = "SC|Equipment")
	UObject* GetPayload() const { return PayloadObject; }
	
	UFUNCTION(BlueprintPure, Category = "SC|Equipment")
	AActor* GetVisualActor() const { return SpawnedActor; }
	
	UFUNCTION(BlueprintPure, Category = "SC|Equipment")
	USCEquipmentComponent* GetEquippedComponent() const { return OwnerComponent; }

private:
	UPROPERTY()
	TObjectPtr<USCEquipmentComponent> OwnerComponent;

	UPROPERTY()
	TObjectPtr<USCEquipmentDefinition> Definition;

	UPROPERTY()
	TObjectPtr<AActor> SpawnedActor;

	UPROPERTY(Transient)
	TArray<TObjectPtr<USCEquipmentAction>> Actions;
	
	UPROPERTY()
	TObjectPtr<UObject> PayloadObject;
};