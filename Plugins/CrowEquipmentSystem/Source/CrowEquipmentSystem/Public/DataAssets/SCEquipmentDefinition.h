// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "InputTriggers.h"
#include "SCEquipmentDefinition.generated.h"

class USCEquipmentInstance;
class USCEquipmentAction;

USTRUCT(BlueprintType)
struct CROWEQUIPMENTSYSTEM_API FSCEquipmentInputBinding
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> InputAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bRouteAllTriggerEvents = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (EditCondition = "!bRouteAllTriggerEvents"))
	ETriggerEvent TriggerEvent = ETriggerEvent::Triggered;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag ActionTag;
};

UCLASS(BlueprintType, Const)
class CROWEQUIPMENTSYSTEM_API USCEquipmentDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FGameplayTag EquipmentId;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FGameplayTag EquipmentType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FGameplayTag SlotTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FName AttachSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	TSubclassOf<AActor> VisualActorClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	TSubclassOf<USCEquipmentInstance> InstanceClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	TArray<TSubclassOf<USCEquipmentAction>> ActionClasses;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FGameplayTagContainer SlotsToClearOnEquip;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment")
	FGameplayTagContainer BlockedTags;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment|Input")
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment|Input")
	int32 InputMappingPriority = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SC|Equipment|Input")
	TArray<FSCEquipmentInputBinding> InputBindings;
};