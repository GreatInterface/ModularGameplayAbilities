// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemGlobals.h"
#include "ModularAbilitySystemGlobals.generated.h"

/**
 * 
 */
UCLASS(Config=Game)
class UModularAbilitySystemGlobals : public UAbilitySystemGlobals
{
	GENERATED_BODY()

//~UAbilitySystemGlobals interface
	virtual FGameplayEffectContext* AllocGameplayEffectContext() const override;
//~End of UAbilitySystemGlobals interface
};
