// Fill out your copyright notice in the Description page of Project Settings.


#include "GEPlayerController.h"
#include "GEPlayerControllerData.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/Pawn.h"

void AGEPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (!InPawn)
	{
		return;
	}

	// Handle Abilities
	IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(InPawn);
	if (AbilitySystemInterface)
	{
		UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface->GetAbilitySystemComponent();
		if (AbilitySystemComponent)
		{
			for (const TSubclassOf<UGameplayAbility>& AbilityClass : AbilitiesToGrant)
			{
				if (AbilityClass)
				{
					FGameplayAbilitySpecHandle Handle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass));
					GrantedAbilityHandles.Add(Handle);
				}
			}
		}
	}

	// Handle Bound Abilities
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (AbilitySystemInterface)
		{
			UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface->GetAbilitySystemComponent();
			if (AbilitySystemComponent)
			{
				int32 InputID = 1000;
				for (const FGEPlayerControllerBoundAbility& BoundAbility : BoundAbilities)
				{
					if (BoundAbility.AbilityClass && BoundAbility.InputAction)
					{
						FGameplayAbilitySpec Spec(BoundAbility.AbilityClass, 1, InputID);
						FGameplayAbilitySpecHandle AbilityHandle = AbilitySystemComponent->GiveAbility(Spec);
						
						FBoundAbilityInstance Instance;
						Instance.AbilitySpecHandle = AbilityHandle;

						// Bind Started (Pressed)
						Instance.InputBindingHandles.Add(EnhancedInputComponent->BindAction(BoundAbility.InputAction, ETriggerEvent::Started, AbilitySystemComponent, &UAbilitySystemComponent::AbilityLocalInputPressed, InputID).GetHandle());

						// Bind Completed (Released)
						Instance.InputBindingHandles.Add(EnhancedInputComponent->BindAction(BoundAbility.InputAction, ETriggerEvent::Completed, AbilitySystemComponent, &UAbilitySystemComponent::AbilityLocalInputReleased, InputID).GetHandle());

						BoundAbilityInstances.Add(Instance);
						InputID++;
					}
				}
			}
		}
	}


	// Handle Input Mapping Contexts
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			for (const FInputMappingContextData& ContextData : InputContextsToAdd)
			{
				if (ContextData.InputMappingContext)
				{
					InputSubsystem->AddMappingContext(ContextData.InputMappingContext, ContextData.Priority);
				}
			}
		}
	}

	if (DataAsset)
	{
		ApplyDataAsset(DataAsset);
	}
}

void AGEPlayerController::ApplyDataAsset(UGEPlayerControllerData* InDataAsset)
{
	if (!InDataAsset)
	{
		return;
	}

	APawn* MyPawn = GetPawn();
	if (!MyPawn)
	{
		return;
	}

	IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(MyPawn);
	UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface ? AbilitySystemInterface->GetAbilitySystemComponent() : nullptr;
	
	if (AbilitySystemComponent)
	{
		for (const TSubclassOf<UGameplayAbility>& AbilityClass : InDataAsset->AbilitiesToGrant)
		{
			if (AbilityClass)
			{
				FGameplayAbilitySpecHandle Handle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass));
				GrantedAbilityHandles.Add(Handle);
			}
		}
	}
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (AbilitySystemComponent)
		{
			int32 InputID = 2000; // Starting from a different range to avoid conflicts
			for (const FGEPlayerControllerBoundAbility& BoundAbility : InDataAsset->BoundAbilities)
			{
				if (BoundAbility.AbilityClass && BoundAbility.InputAction)
				{
					FGameplayAbilitySpec Spec(BoundAbility.AbilityClass, 1, InputID);
					FGameplayAbilitySpecHandle AbilityHandle = AbilitySystemComponent->GiveAbility(Spec);
					
					FBoundAbilityInstance Instance;
					Instance.AbilitySpecHandle = AbilityHandle;

					// Bind Started (Pressed)
					Instance.InputBindingHandles.Add(EnhancedInputComponent->BindAction(BoundAbility.InputAction, ETriggerEvent::Started, AbilitySystemComponent, &UAbilitySystemComponent::AbilityLocalInputPressed, InputID).GetHandle());

					// Bind Completed (Released)
					Instance.InputBindingHandles.Add(EnhancedInputComponent->BindAction(BoundAbility.InputAction, ETriggerEvent::Completed, AbilitySystemComponent, &UAbilitySystemComponent::AbilityLocalInputReleased, InputID).GetHandle());

					BoundAbilityInstances.Add(Instance);
					InputID++;
				}
			}
		}
	}
	
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			for (const FInputMappingContextData& ContextData : InDataAsset->InputContextsToAdd)
			{
				if (ContextData.InputMappingContext)
				{
					InputSubsystem->AddMappingContext(ContextData.InputMappingContext, ContextData.Priority);
				}
			}
		}
	}
}

void AGEPlayerController::OnUnPossess()
{
	ClearAbilitiesAndInput();

	Super::OnUnPossess();
}

void AGEPlayerController::ClearAbilitiesAndInput()
{
	APawn* PossessedPawn = GetPawn();

	// Remove Abilities
	if (PossessedPawn)
	{
		IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(PossessedPawn);
		if (AbilitySystemInterface)
		{
			UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface->GetAbilitySystemComponent();
			if (AbilitySystemComponent)
			{
				for (const FGameplayAbilitySpecHandle& Handle : GrantedAbilityHandles)
				{
					if (Handle.IsValid())
					{
						AbilitySystemComponent->ClearAbility(Handle);
					}
				}
				
				for (const FBoundAbilityInstance& Instance : BoundAbilityInstances)
				{
					if (Instance.AbilitySpecHandle.IsValid())
					{
						AbilitySystemComponent->ClearAbility(Instance.AbilitySpecHandle);
					}
				}
			}
		}
	}
	GrantedAbilityHandles.Empty();

	// Remove Bound Ability Inputs
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		for (const FBoundAbilityInstance& Instance : BoundAbilityInstances)
		{
			for (uint32 Handle : Instance.InputBindingHandles)
			{
				EnhancedInputComponent->RemoveBindingByHandle(Handle);
			}
		}
	}
	BoundAbilityInstances.Empty();

	// Remove Input Mapping Contexts
	if (ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			for (const FInputMappingContextData& ContextData : InputContextsToAdd)
			{
				if (ContextData.InputMappingContext)
				{
					InputSubsystem->RemoveMappingContext(ContextData.InputMappingContext);
				}
			}
		}
	}
}