// Copyright Epic Games, Inc. All Rights Reserved.

#include "GameplayAbilities/ModularGameplayEffectContext.h"

#include "Engine/HitResult.h"
#include "PhysicalMaterials/PhysicalMaterial.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModularGameplayEffectContext)

class FArchive;

FModularGameplayEffectContext* FModularGameplayEffectContext::ExtractEffectContext(struct FGameplayEffectContextHandle Handle)
{
	FGameplayEffectContext* BaseEffectContext = Handle.Get();
	if ((BaseEffectContext != nullptr) && BaseEffectContext->GetScriptStruct()->IsChildOf(FModularGameplayEffectContext::StaticStruct()))
	{
		return (FModularGameplayEffectContext*)BaseEffectContext;
	}

	return nullptr;
}

void FModularGameplayEffectContext::SetAbilitySource(const IModularAbilitySourceInterface* InObject,
												  float InSourceLevel)
{
	AbilitySourceObject = MakeWeakObjectPtr(Cast<const UObject>(InObject));
	//SourceLevel = InSourceLevel;
}

const IModularAbilitySourceInterface* FModularGameplayEffectContext::GetAbilitySource() const
{
	return Cast<IModularAbilitySourceInterface>(AbilitySourceObject.Get());
}

const UPhysicalMaterial* FModularGameplayEffectContext::GetPhysicalMaterial() const
{
	if (const FHitResult* HitResultPtr = GetHitResult())
	{
		return HitResultPtr->PhysMaterial.Get();
	}
	return nullptr;
}

