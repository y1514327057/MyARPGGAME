// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AbilitiySystem/Abilities/GAS_GameplayAbility.h"
#include "GAS_HitReact.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGAS_HitReact : public UGAS_GameplayAbility
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable,Category="Crash|Abilities")
	void CacheHitDirectionVectors(AActor* Instigator);
	
	UPROPERTY(BlueprintReadOnly,Category="Crash|Abilities")
	FVector AvatarForward;
	
	UPROPERTY(BlueprintReadOnly,Category="Crash|Abilities")
	FVector ToInstigator;
};
