// Copyright (c) 2026 SuspectCrow. All rights reserved.

#include "Components/SCEquipmentComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "DataAssets/SCEquipmentDefinition.h"
#include "Objects/SCEquipmentInstance.h"

USCEquipmentComponent::USCEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USCEquipmentComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool USCEquipmentComponent::EquipDefinition(USCEquipmentDefinition* Definition, UObject* Payload)
{
	if (!Definition) return false;

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return false;

	const FGameplayTag SlotTag = Definition->SlotTag;
	if (!SlotTag.IsValid()) return false;
	
	for (const FGameplayTag& ClearSlotTag : Definition->SlotsToClearOnEquip)
	{
		UnequipBySlot(ClearSlotTag, true);
	}
	
	if (TObjectPtr<USCEquipmentInstance>* Existing = EquippedBySlot.Find(SlotTag))
	{
		UnbindEquipmentInputForSlot(SlotTag);

		if (Existing->Get())
		{
			Existing->Get()->Unequip();
		}
		EquippedBySlot.Remove(SlotTag);
	}
	
	UClass* const InstanceClass = Definition->InstanceClass ? Definition->InstanceClass.Get() : USCEquipmentInstance::StaticClass();
	
	USCEquipmentInstance* NewInstance = NewObject<USCEquipmentInstance>(this, InstanceClass);
	if (!NewInstance) return false;

	NewInstance->Initialize(this, Definition, Payload);
	EquippedBySlot.Add(SlotTag, NewInstance);
	NewInstance->Equip();

	if (CachedInputComponent)
	{
		BindEquipmentInputForSlot(SlotTag, Definition);
	}
	
	return true;
}

bool USCEquipmentComponent::UnequipBySlot(FGameplayTag SlotTag, bool bIncludeChildren)
{
	if (!SlotTag.IsValid()) return false;

	TArray<FGameplayTag> TagsToRemove;

	if (bIncludeChildren)
	{
		for (const TTuple<FGameplayTag, TObjectPtr<USCEquipmentInstance>>& Pair : EquippedBySlot)
		{
			if (Pair.Key.MatchesTag(SlotTag))
			{
				TagsToRemove.Add(Pair.Key);
			}
		}
	}
	else
	{
		if (EquippedBySlot.Contains(SlotTag))
		{
			TagsToRemove.Add(SlotTag);
		}
	}

	bool bAnyUnequipped = false;

	for (const FGameplayTag& Tag : TagsToRemove)
	{
		if (TObjectPtr<USCEquipmentInstance>* Existing = EquippedBySlot.Find(Tag))
		{
			if (USCEquipmentInstance* Instance = Existing->Get())
			{
				UnbindEquipmentInputForSlot(Tag);
				Instance->Unequip();
				bAnyUnequipped = true;
			}
		}
		EquippedBySlot.Remove(Tag);
	}

	return bAnyUnequipped;
}

bool USCEquipmentComponent::ExecuteEquipmentAction(FGameplayTag SlotTag, FGameplayTag ActionTag, const FInputActionInstance& InputActionInstance, FInputActionValue ActionValue)
{
	if (!SlotTag.IsValid() || !ActionTag.IsValid()) return false;

	TObjectPtr<USCEquipmentInstance>* Existing = EquippedBySlot.Find(SlotTag);
	if (!Existing || !Existing->Get()) return false;

	return Existing->Get()->ExecuteAction(ActionTag, InputActionInstance, ActionValue);
}

USCEquipmentInstance* USCEquipmentComponent::GetEquippedInstance(FGameplayTag SlotTag) const
{
	if (const TObjectPtr<USCEquipmentInstance>* Existing = EquippedBySlot.Find(SlotTag))
	{
		return Existing->Get();
	}
	return nullptr;
}

void USCEquipmentComponent::SetupEquipmentInputComponent(UEnhancedInputComponent* InputComponent)
{
	CachedInputComponent = InputComponent;
	
	for (auto& [SlotTag, Instance] : EquippedBySlot)
	{
		if (Instance && Instance->GetDefinition())
		{
			BindEquipmentInputForSlot(SlotTag, Instance->GetDefinition());
		}
	}
}

bool USCEquipmentComponent::TryInitializeEquipmentInput()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn)
	{
		return false;
	}
	
	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(OwnerPawn->InputComponent);
	if (!EIC)
	{
		return false;
	}

	SetupEquipmentInputComponent(EIC);
	return true;
}

void USCEquipmentComponent::BindEquipmentInputForSlot(FGameplayTag SlotTag, const USCEquipmentDefinition* Definition)
{
	if (!CachedInputComponent || !Definition) return;

	if (Definition->InputMappingContext.Get())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Sub = GetInputSubsystem())
		{
			Sub->AddMappingContext(Definition->InputMappingContext.Get(), Definition->InputMappingPriority);
		}
	}
	
	for (const FSCEquipmentInputBinding& Binding : Definition->InputBindings)
	{
		if (!Binding.InputAction.Get() || !Binding.ActionTag.IsValid()) continue;
		
		const FSCInputKey Key{FObjectKey(Binding.InputAction.Get())};
		FSCInputRoute NewRoute{SlotTag, Binding.ActionTag};
		
		InputRouteMap.FindOrAdd(Key).AddUnique(NewRoute);
		
		if (!InputBindingHandles.Contains(Key))
		{
			TArray<uint32>& Handles = InputBindingHandles.Add(Key);
			const UInputAction* IA = Binding.InputAction.Get();

			TArray<ETriggerEvent> EventsToBind;
			if (Binding.bRouteAllTriggerEvents)
			{
				EventsToBind.Add(ETriggerEvent::Started);
				EventsToBind.Add(ETriggerEvent::Triggered);
				EventsToBind.Add(ETriggerEvent::Completed);
				EventsToBind.Add(ETriggerEvent::Canceled);
			}
			else
			{
				EventsToBind.Add(Binding.TriggerEvent);
			}

			for (ETriggerEvent Event : EventsToBind)
			{
				Handles.Add(CachedInputComponent->BindAction(IA, Event, this, &USCEquipmentComponent::HandleEquipmentInput).GetHandle());
			}
		}
	}
}

void USCEquipmentComponent::UnbindEquipmentInputForSlot(FGameplayTag SlotTag)
{
	if (const TObjectPtr<USCEquipmentInstance>* Instance = EquippedBySlot.Find(SlotTag))
	{
		if (const USCEquipmentDefinition* Def = Instance->Get() ? Instance->Get()->GetDefinition() : nullptr)
		{
			if (Def->InputMappingContext.Get())
			{
				if (UEnhancedInputLocalPlayerSubsystem* Sub = GetInputSubsystem())
				{
					Sub->RemoveMappingContext(Def->InputMappingContext.Get());
				}
			}
			
			for (const FSCEquipmentInputBinding& Binding : Def->InputBindings)
			{
				if (!Binding.InputAction.Get()) continue;

				const FSCInputKey Key{FObjectKey(Binding.InputAction.Get())};
				if (TArray<FSCInputRoute>* Routes = InputRouteMap.Find(Key))
				{
					Routes->RemoveAll([SlotTag](const FSCInputRoute& Route) { return Route.SlotTag == SlotTag; });
					
					if (Routes->IsEmpty())
					{
						InputRouteMap.Remove(Key);
						
						if (TArray<uint32>* Handles = InputBindingHandles.Find(Key))
						{
							if (CachedInputComponent)
							{
								for (uint32 Handle : *Handles)
								{
									CachedInputComponent->RemoveBindingByHandle(Handle);
								}
							}
							InputBindingHandles.Remove(Key);
						}
					}
				}
			}
		}
	}
}

void USCEquipmentComponent::HandleEquipmentInput(const FInputActionInstance& Instance)
{
	const FSCInputKey Key{FObjectKey(Instance.GetSourceAction())};
	
	if (const TArray<FSCInputRoute>* Routes = InputRouteMap.Find(Key))
	{
		const FInputActionValue ActionValue = Instance.GetValue();
		
		const TArray<FSCInputRoute> RoutesCopy = *Routes;

		for (const FSCInputRoute& Route : RoutesCopy)
		{
			ExecuteEquipmentAction(Route.SlotTag, Route.ActionTag, Instance, ActionValue);
		}
	}
}

UEnhancedInputLocalPlayerSubsystem* USCEquipmentComponent::GetInputSubsystem() const
{
	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn) return nullptr;

	const APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController());
	if (!PC) return nullptr;

	return ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
}