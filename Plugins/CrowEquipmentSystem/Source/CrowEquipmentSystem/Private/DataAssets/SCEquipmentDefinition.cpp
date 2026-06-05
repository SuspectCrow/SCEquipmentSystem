// Copyright (c) 2026 SuspectCrow. All rights reserved.

#include "DataAssets/SCEquipmentDefinition.h"

FPrimaryAssetId USCEquipmentDefinition::GetPrimaryAssetId() const
{
	const FName AssetTypeName = GetClass()->GetFName();
	const FName AssetName = EquipmentId.IsValid() ? EquipmentId.GetTagName() : GetFName();

	return FPrimaryAssetId(AssetTypeName, AssetName);
}