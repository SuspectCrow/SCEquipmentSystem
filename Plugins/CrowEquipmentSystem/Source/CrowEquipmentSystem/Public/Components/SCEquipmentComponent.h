// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagAssetInterface.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "UObject/ObjectKey.h"
#include "InputTriggers.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "SCEquipmentComponent.generated.h"

class USCEquipmentDefinition;
class USCEquipmentInstance;
class UEnhancedInputComponent;
class UEnhancedInputLocalPlayerSubsystem;

UCLASS(ClassGroup=(Equipment), meta=(BlueprintSpawnableComponent))
class CROWEQUIPMENTSYSTEM_API USCEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USCEquipmentComponent();
	
	virtual void BeginPlay() override;

	/**
	 * @param Definition The data asset containing the equipment configuration
	 * @return True if the equipment was successfully initialized and equipped
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Equipment")
	bool EquipDefinition(USCEquipmentDefinition* Definition, UObject* Payload = nullptr);

	/**
	 * @param SlotTag The gameplay tag representing the target slot to unequip
	 * @param bIncludeChildren If true, unequips all items in slots that match or are children of SlotTag
	 * @return True if at least one item was found and successfully unequipped
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Equipment")
	bool UnequipBySlot(FGameplayTag SlotTag, bool bIncludeChildren = false);

	/**
	 * @param SlotTag The gameplay tag representing the target slot
	 * @param ActionTag The specific action tag to route to the equipment instance
	 * @param InputActionInstance The payload containing the input state
	 * @param ActionValue The payload containing the axis or digital value of the input
	 * @return True if the action was successfully handled by the equipment
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Equipment")
	bool ExecuteEquipmentAction(FGameplayTag SlotTag, FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue);

	/**
	 * @param SlotTag The gameplay tag representing the slot to query
	 * @return The equipment instance currently occupying the specified slot, or nullptr
	 */
	UFUNCTION(BlueprintPure, Category = "SC|Equipment")
	USCEquipmentInstance* GetEquippedInstance(FGameplayTag SlotTag) const;
	
	UFUNCTION(BlueprintCallable, Category = "SC|Equipment|Input")
	void SetupEquipmentInputComponent(UEnhancedInputComponent* InputComponent);
	
	UFUNCTION(BlueprintCallable, Category = "SC|Equipment|Input")
	bool TryInitializeEquipmentInput();

private:
	UPROPERTY(Transient, VisibleAnywhere)
	TMap<FGameplayTag, TObjectPtr<USCEquipmentInstance>> EquippedBySlot;
	
	UPROPERTY(Transient)
	TObjectPtr<UEnhancedInputComponent> CachedInputComponent;

	struct FSCInputRoute
	{
		FGameplayTag SlotTag;
		FGameplayTag ActionTag;

		bool operator==(const FSCInputRoute& Other) const
		{ return SlotTag == Other.SlotTag && ActionTag == Other.ActionTag; }
	};
	
	struct FSCInputKey
	{
		FObjectKey ActionKey;

		bool operator==(const FSCInputKey& O) const
		{ return ActionKey == O.ActionKey; }

		friend uint32 GetTypeHash(const FSCInputKey& K)
		{ return GetTypeHash(K.ActionKey); }
	};
	
	TMap<FSCInputKey, TArray<FSCInputRoute>> InputRouteMap;
	TMap<FSCInputKey, TArray<uint32>> InputBindingHandles;

	void BindEquipmentInputForSlot(FGameplayTag SlotTag, const USCEquipmentDefinition* Definition);
	void UnbindEquipmentInputForSlot(FGameplayTag SlotTag);
	void HandleEquipmentInput(const FInputActionInstance& Instance);
	UEnhancedInputLocalPlayerSubsystem* GetInputSubsystem() const;
};