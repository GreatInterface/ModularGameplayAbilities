// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonPlayerController.h"
#include "ModularAbilityPlayerState.h"
#include "ActorComponent/ModularAbilitySystemComponent.h"
#include "Camera/CameraAssistInterface.h"
#include "ModularAbilityPlayerController.generated.h"

#define UE_API MODULARGAMEPLAYABILITIES_API

UCLASS(MinimalAPI, Config = Game, Meta = (ShortTooltip = "The base player controller class used by Modular Gameplay Abilities."))
class AModularAbilityPlayerController : public ACommonPlayerController, public ICameraAssistInterface
{
	GENERATED_BODY()

public:
	UE_API AModularAbilityPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category = "ModularAbility|PlayerController")
	UE_API AModularAbilityPlayerState* GetModularAbilityPlayerState() const;

	UFUNCTION(BlueprintCallable, Category = "ModularAbility|PlayerController")
	UE_API UModularAbilitySystemComponent* GetModularAbilitySystemComponent() const;
	
	
	//~AActor interface
	UE_API virtual void PreInitializeComponents() override;
	UE_API virtual void BeginPlay() override;
	UE_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	UE_API virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//~End of AActor interface

	//~AController interface
	UE_API virtual void OnPossess(APawn* InPawn) override;
	UE_API virtual void OnUnPossess() override;
	UE_API virtual void InitPlayerState() override;
	UE_API virtual void CleanupPlayerState() override;
	UE_API virtual void OnRep_PlayerState() override;
	//~End of AController interface

	//~APlayerController interface
	UE_API virtual void ReceivedPlayer() override;
	UE_API virtual void PlayerTick(float DeltaTime) override;
	UE_API virtual void SetPlayer(UPlayer* InPlayer) override;
	UE_API virtual void UpdateHiddenComponents(const FVector& ViewLocation, TSet<FPrimitiveComponentId>& OutHiddenComponents) override;
	UE_API virtual void PreProcessInput(const float DeltaTime, const bool bGamePaused) override;
	UE_API virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;
	//~End of APlayerController interface

	UE_API virtual void OnCameraPenetratingTarget() override;
	
private:
	UPROPERTY()
	TObjectPtr<APlayerState> LastSeenPlayerState;

protected:
	// Called when the player state is set or cleared
	UE_API virtual void OnPlayerStateChanged();

private:
	void BroadcastOnPlayerStateChanged();

protected:
	
	bool bHideViewTargetPawnNextFrame = false;

};

#undef UE_API