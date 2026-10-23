// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AbilitiySystem/Abilities/GAS_GameplayAbility.h"
#include "GAS_Primary.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGAS_Primary : public UGAS_GameplayAbility
{
	GENERATED_BODY()

	//复用能力  比如说碰撞检测
	//技能公共类
public:
	UFUNCTION(BlueprintCallable, Category="Crash|Abilities")
	void SendHitReactEventToActors(const TArray<AActor*> ActorHit);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Crash|Abilities")
	float HitBoxRadius = 100.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Crash|Abilities")
	float HitBoxForwardOffset = 200.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Crash|Abilities")
	float HitBoxElevationOffset = 20.f;
};
