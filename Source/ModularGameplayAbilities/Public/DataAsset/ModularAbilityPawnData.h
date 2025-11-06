// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilities/ModularAbilitySet.h"
#include "GameplayFramework/Pawn/ModularPawnData.h"
#include "ModularAbilityPawnData.generated.h"


UCLASS()
class MODULARGAMEPLAYABILITIES_API UModularAbilityPawnData : public UModularPawnData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ModularGameplayAbilities|Abilities")
	TArray<TObjectPtr<UModularAbilitySet>> AbilitySets;
};
