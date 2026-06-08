// Copyright (c) 2026 SuspectCrow. All rights reserved.

#include "Objects/SCEquipmentInstance.h"
#include "Components/SCEquipmentComponent.h"
#include "DataAssets/SCEquipmentDefinition.h"
#include "Interfaces/SCEquipmentAttachProvider.h"
#include "Interfaces/USCEquipmentActorInterface.h"
#include "Objects/SCEquipmentAction.h"

void USCEquipmentInstance::Initialize(USCEquipmentComponent* InOwner, USCEquipmentDefinition* InDefinition, UObject* InPayload)
{
	OwnerComponent = InOwner;
	Definition = InDefinition;
	PayloadObject = InPayload;
	Actions.Reset();

	if (!Definition)
	{
		return;
	}

	for (const TSubclassOf<USCEquipmentAction>& ActionClass : Definition->ActionClasses)
	{
		if (!*ActionClass) continue;

		USCEquipmentAction* NewAction = NewObject<USCEquipmentAction>(this, ActionClass);
		if (NewAction)
		{
			Actions.Add(NewAction);
		}
	}
}

static USceneComponent* ResolveAttachComponent(AActor* OwnerActor, FGameplayTag SlotTag)
{
	if (!OwnerActor) return nullptr;

	if (OwnerActor->GetClass()->ImplementsInterface(USCEquipmentAttachProvider::StaticClass()))
	{
		USceneComponent* ProviderComponent = ISCEquipmentAttachProvider::Execute_GetEquipmentAttachComponent(OwnerActor, SlotTag);
		if (ProviderComponent)
		{
			return ProviderComponent;
		}
	}

	if (USceneComponent* RootScene = Cast<USceneComponent>(OwnerActor->GetRootComponent()))
	{
		return RootScene;
	}

	return OwnerActor->FindComponentByClass<USceneComponent>();
}

void USCEquipmentInstance::Equip_Implementation()
{
	if (!OwnerComponent || !Definition) return;
	
	AActor* OwnerActor = OwnerComponent->GetOwner();
	if (!OwnerActor) return;

	if (Definition->VisualActorClass)
	{
		FActorSpawnParameters Params;
		Params.Owner = OwnerActor;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		SpawnedActor = OwnerActor->GetWorld()->SpawnActor<AActor>(Definition->VisualActorClass, FTransform::Identity, Params);
	}

	if (SpawnedActor)
	{
		if (USceneComponent* AttachComp = ResolveAttachComponent(OwnerActor, Definition->SlotTag))
		{
			SpawnedActor->AttachToComponent(AttachComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, Definition->AttachSocketName != NAME_None ? Definition->AttachSocketName : NAME_None);
		}
	}

	TArray<TObjectPtr<USCEquipmentAction>> ActionsCopy = Actions;
	for (TObjectPtr<USCEquipmentAction>& Action : ActionsCopy)
	{
		if (Action)
		{
			Action->OnEquipped(OwnerActor, this);
		}
	}

	if (SpawnedActor && SpawnedActor->GetClass()->ImplementsInterface(UUSCEquipmentActorInterface::StaticClass()))
	{
		IUSCEquipmentActorInterface::Execute_OnEquipped(SpawnedActor, this);
	}

	OnEquipped();
}

void USCEquipmentInstance::Unequip_Implementation()
{
	OnUnequipped();

	AActor* OwnerActor = OwnerComponent ? OwnerComponent->GetOwner() : nullptr;

	if (SpawnedActor && SpawnedActor->GetClass()->ImplementsInterface(UUSCEquipmentActorInterface::StaticClass()))
	{
		IUSCEquipmentActorInterface::Execute_OnUnequipped(SpawnedActor);
	}

	TArray<TObjectPtr<USCEquipmentAction>> ActionsCopy = Actions;
	for (TObjectPtr<USCEquipmentAction>& Action : ActionsCopy)
	{
		if (Action && OwnerActor)
		{
			Action->OnUnequipped(OwnerActor, this);
		}
	}
	Actions.Empty();

	if (SpawnedActor)
	{
		SpawnedActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		SpawnedActor->Destroy();
		SpawnedActor = nullptr;
	}
}

bool USCEquipmentInstance::ExecuteAction_Implementation(FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue)
{
	if (!OwnerComponent || !Definition || !ActionTag.IsValid()) return false;
	
	AActor* OwnerActor = OwnerComponent->GetOwner();
	bool bActionHandled = false;

	TArray<TObjectPtr<USCEquipmentAction>> ActionsCopy = Actions;

	for (TObjectPtr<USCEquipmentAction>& Action : ActionsCopy)
	{
		if (Action && Action->CanExecuteAction(OwnerActor, this, ActionTag))
		{
			Action->ExecuteAction(OwnerActor, this, ActionTag, InputActionInstance, ActionValue);
			bActionHandled = true;
		}
	}

	if (SpawnedActor && SpawnedActor->GetClass()->ImplementsInterface(UUSCEquipmentActorInterface::StaticClass()))
	{
		IUSCEquipmentActorInterface::Execute_OnEquipmentActionExecuted(SpawnedActor, ActionTag);
		bActionHandled = true;
	}
	
	return bActionHandled;
}

void USCEquipmentInstance::OnEquipped_Implementation()
{
	
}

void USCEquipmentInstance::OnUnequipped_Implementation()
{
	
}

USCEquipmentDefinition* USCEquipmentInstance::GetDefinition() const
{
	return Definition;
}
