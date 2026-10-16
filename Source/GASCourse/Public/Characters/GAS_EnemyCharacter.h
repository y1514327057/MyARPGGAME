// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "GAS_BaseCharacter.h"
#include "GAS_EnemyCharacter.generated.h"

class UAttributeSet;

UCLASS()
class GASCOURSE_API AGAS_EnemyCharacter : public AGAS_BaseCharacter
{
	GENERATED_BODY()

public:
	AGAS_EnemyCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;


	//参数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Crash|AI")
	float AcceptanceRadius{500.f};
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Crash|AI")
	float MinAttackDelay{.1f};
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Crash|AI")
	float MaxAttackDelay{.5f};

	
	UFUNCTION(BlueprintImplementableEvent)
	float GetTimelineLength();
	
protected:
	virtual void BeginPlay() override;
	virtual void HandleDeath() override;
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
