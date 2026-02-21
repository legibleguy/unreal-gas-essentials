// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "GameplayEffectVolume.generated.h"

class UAbilitySystemComponent;
class UBoxComponent;

/**
 * Actor that applies gameplay effects to actors that overlap it.
 * Optionally removes effects when actors leave the volume.
 */
UCLASS()
class GASESSENTIALSCHARACTER_API AGameplayEffectVolume : public AActor
{
	GENERATED_BODY()

public:
	AGameplayEffectVolume();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> CollisionComponent;

	// Gameplay effects to apply to overlapping actors
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffectsToApply;

	// If true, removes applied effects when actors end overlap
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay Effects")
	bool bRemoveEffectsOnEndOverlap = false;

	// Level of the gameplay effect
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gameplay Effects")
	float EffectLevel = 1.0f;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
	// Maps actors to their active gameplay effect handles
	TMap<TWeakObjectPtr<AActor>, TArray<FActiveGameplayEffectHandle>> ActiveEffectHandles;

	void ApplyEffectsToActor(AActor* TargetActor);
	void RemoveEffectsFromActor(AActor* TargetActor);
};
