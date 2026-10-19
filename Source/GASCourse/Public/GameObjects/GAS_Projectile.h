// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GAS_Projectile.generated.h"

class UGameplayEffect;
class UProjectileMovementComponent;

UCLASS()
class GASCOURSE_API AGAS_Projectile : public AActor
{
	GENERATED_BODY()

public:
	AGAS_Projectile();

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Crash|Damage", meta=(ExposeOnSpawn, ClampMin="0.0"))
	float Damage{-25.f};

	UFUNCTION(BlueprintImplementableEvent,Category="Crash|Projectile")
	void SpawnImpactEffect();
private:
	UPROPERTY(VisibleAnywhere, Category="Crash|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditAnywhere, Category="Crash|Damage")
	TSubclassOf<UGameplayEffect> DamageEffect;
};
