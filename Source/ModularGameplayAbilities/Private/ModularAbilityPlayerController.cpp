// Copyright Epic Games, Inc. All Rights Reserved.

#include "ModularAbilityPlayerController.h"
#include "Components/PrimitiveComponent.h"
#include "ModularAbilityPlayerState.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemGlobals.h"
#include "Camera/ModalPlayerCameraManager.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(ModularAbilityPlayerController)

namespace ModularAbility
{
	namespace Input
	{
		static int32 ShouldAlwaysPlayForceFeedback = 0;
		static FAutoConsoleVariableRef CVarShouldAlwaysPlayForceFeedback(TEXT("ModularAbilityPC.ShouldAlwaysPlayForceFeedback"),
			ShouldAlwaysPlayForceFeedback,
			TEXT("Should force feedback effects be played, even if the last input device was not a gamepad?"));
	}
}

AModularAbilityPlayerController::AModularAbilityPlayerController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PlayerCameraManagerClass = AModalPlayerCameraManager::StaticClass();
}

void AModularAbilityPlayerController::PreInitializeComponents()
{
	Super::PreInitializeComponents();
}

void AModularAbilityPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetActorHiddenInGame(false);
}

void AModularAbilityPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void AModularAbilityPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Disable replicating the PC target view as it doesn't work well for replays or client-side spectating.
	// The engine TargetViewRotation is only set in APlayerController::TickActor if the server knows ahead of time that 
	// a specific pawn is being spectated and it only replicates down for COND_OwnerOnly.
	// In client-saved replays, COND_OwnerOnly is never true and the target pawn is not always known at the time of recording.
	// To support client-saved replays, the replication of this was moved to ReplicatedViewRotation and updated in PlayerTick.
	DISABLE_REPLICATED_PROPERTY(APlayerController, TargetViewRotation);
}

void AModularAbilityPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();
}

void AModularAbilityPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	
	AModularAbilityPlayerState* ModularAbilityPlayerState = GetModularAbilityPlayerState();

	if (PlayerCameraManager && ModularAbilityPlayerState)
	{
		APawn* TargetPawn = PlayerCameraManager->GetViewTargetPawn();

		if (TargetPawn)
		{
			// Update view rotation on the server so it replicates
			if (HasAuthority() || TargetPawn->IsLocallyControlled())
			{
				ModularAbilityPlayerState->SetReplicatedViewRotation(TargetPawn->GetViewRotation());
			}

			// Update the target view rotation if the pawn isn't locally controlled
			if (!TargetPawn->IsLocallyControlled())
			{
				ModularAbilityPlayerState = TargetPawn->GetPlayerState<AModularAbilityPlayerState>();
				if (ModularAbilityPlayerState)
				{
					// Get it from the spectated pawn's player state, which may not be the same as the PC's playerstate
					TargetViewRotation = ModularAbilityPlayerState->GetReplicatedViewRotation();
				}
			}
		}
	}
}

AModularAbilityPlayerState* AModularAbilityPlayerController::GetModularAbilityPlayerState() const
{
	return CastChecked<AModularAbilityPlayerState>(PlayerState, ECastCheckedType::NullAllowed);
}

UModularAbilitySystemComponent* AModularAbilityPlayerController::GetModularAbilitySystemComponent() const
{
	const AModularAbilityPlayerState* ModularAbilityPS = GetModularAbilityPlayerState();
	return (ModularAbilityPS ? ModularAbilityPS->GetModularAbilitySystemComponent() : nullptr);
}



void AModularAbilityPlayerController::OnPlayerStateChanged()
{
	// Empty, place for derived classes to implement without having to hook all the other events
}

void AModularAbilityPlayerController::BroadcastOnPlayerStateChanged()
{
	OnPlayerStateChanged();
	
	LastSeenPlayerState = PlayerState;
}

void AModularAbilityPlayerController::InitPlayerState()
{
	Super::InitPlayerState();
	BroadcastOnPlayerStateChanged();
}

void AModularAbilityPlayerController::CleanupPlayerState()
{
	Super::CleanupPlayerState();
	BroadcastOnPlayerStateChanged();
}

void AModularAbilityPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	BroadcastOnPlayerStateChanged();

	// When we're a client connected to a remote server, the player controller may replicate later than the PlayerState and AbilitySystemComponent.
	// However, TryActivateAbilitiesOnSpawn depends on the player controller being replicated in order to check whether on-spawn abilities should
	// execute locally. Therefore once the PlayerController exists and has resolved the PlayerState, try once again to activate on-spawn abilities.
	// On other net modes the PlayerController will never replicate late, so ModularAbilityASC's own TryActivateAbilitiesOnSpawn calls will succeed. The handling 
	// here is only for when the PlayerState and ASC replicated before the PC and incorrectly thought the abilities were not for the local player.
	if (GetWorld()->IsNetMode(NM_Client))
	{
		if (AModularAbilityPlayerState* ModularAbilityPS = GetPlayerState<AModularAbilityPlayerState>())
		{
			if (auto* ModularAbilityASC = ModularAbilityPS->GetModularAbilitySystemComponent())
			{
				ModularAbilityASC->RefreshAbilityActorInfo();
				ModularAbilityASC->TryActivateAbilitiesOnSpawn();
			}
		}
	}
}

void AModularAbilityPlayerController::SetPlayer(UPlayer* InPlayer)
{
	Super::SetPlayer(InPlayer);

	//TODO : Local Player
	// if (const UModularAbilityLocalPlayer* ModularAbilityLocalPlayer = Cast<UModularAbilityLocalPlayer>(InPlayer))
	// {
	// 	UModularAbilitySettingsShared* UserSettings = ModularAbilityLocalPlayer->GetSharedSettings();
	// 	UserSettings->OnSettingChanged.AddUObject(this, &ThisClass::OnSettingsChanged);
	//
	// 	OnSettingsChanged(UserSettings);
	// }
}

// void AModularAbilityPlayerController::OnSettingsChanged(UModularAbilitySettingsShared* InSettings)
// {
// 	bForceFeedbackEnabled = InSettings->GetForceFeedbackEnabled();
// }


void AModularAbilityPlayerController::PreProcessInput(const float DeltaTime, const bool bGamePaused)
{
	Super::PreProcessInput(DeltaTime, bGamePaused);
}

void AModularAbilityPlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
	if (auto* ModularAbilityASC = GetModularAbilitySystemComponent())
	{
		ModularAbilityASC->ProcessAbilityInput(DeltaTime, bGamePaused);
	}

	Super::PostProcessInput(DeltaTime, bGamePaused);
}

void AModularAbilityPlayerController::OnCameraPenetratingTarget()
{
	bHideViewTargetPawnNextFrame = true;
}

void AModularAbilityPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}


void AModularAbilityPlayerController::UpdateHiddenComponents(const FVector& ViewLocation, TSet<FPrimitiveComponentId>& OutHiddenComponents)
{
	Super::UpdateHiddenComponents(ViewLocation, OutHiddenComponents);

	if (bHideViewTargetPawnNextFrame)
	{
		AActor* const ViewTargetPawn = PlayerCameraManager ? Cast<AActor>(PlayerCameraManager->GetViewTarget()) : nullptr;
		if (ViewTargetPawn)
		{
			// internal helper func to hide all the components
			auto AddToHiddenComponents = [&OutHiddenComponents](const TInlineComponentArray<UPrimitiveComponent*>& InComponents)
			{
				// add every component and all attached children
				for (UPrimitiveComponent* Comp : InComponents)
				{
					if (Comp->IsRegistered())
					{
						OutHiddenComponents.Add(Comp->GetPrimitiveSceneId());

						for (USceneComponent* AttachedChild : Comp->GetAttachChildren())
						{
							static FName NAME_NoParentAutoHide(TEXT("NoParentAutoHide"));
							UPrimitiveComponent* AttachChildPC = Cast<UPrimitiveComponent>(AttachedChild);
							if (AttachChildPC && AttachChildPC->IsRegistered() && !AttachChildPC->ComponentTags.Contains(NAME_NoParentAutoHide))
							{
								OutHiddenComponents.Add(AttachChildPC->GetPrimitiveSceneId());
							}
						}
					}
				}
			};

			//TODO Solve with an interface.  Gather hidden components or something.
			//TODO Hiding isn't awesome, sometimes you want the effect of a fade out over a proximity, needs to bubble up to designers.

			// hide pawn's components
			TInlineComponentArray<UPrimitiveComponent*> PawnComponents;
			ViewTargetPawn->GetComponents(PawnComponents);
			AddToHiddenComponents(PawnComponents);

			//// hide weapon too
			//if (ViewTargetPawn->CurrentWeapon)
			//{
			//	TInlineComponentArray<UPrimitiveComponent*> WeaponComponents;
			//	ViewTargetPawn->CurrentWeapon->GetComponents(WeaponComponents);
			//	AddToHiddenComponents(WeaponComponents);
			//}
		}

		// we consumed it, reset for next frame
		bHideViewTargetPawnNextFrame = false;
	}
}

void AModularAbilityPlayerController::OnUnPossess()
{
	// Make sure the pawn that is being unpossessed doesn't remain our ASC's avatar actor
	if (APawn* PawnBeingUnpossessed = GetPawn())
	{
		if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(PlayerState))
		{
			if (ASC->GetAvatarActor() == PawnBeingUnpossessed)
			{
				ASC->SetAvatarActor(nullptr);
			}
		}
	}

	Super::OnUnPossess();
}
