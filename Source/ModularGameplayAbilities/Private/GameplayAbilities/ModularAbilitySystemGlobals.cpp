// Fill out your copyright notice in the Description page of Project Settings.


#include "ModularAbilitySystemGlobals.h"

#include "GameplayAbilities/ModularGameplayEffectContext.h"

FGameplayEffectContext* UModularAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FModularGameplayEffectContext();
}
