// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "GAS_PlayerState.generated.h"

class UAttributeSet;
/**
 * 
 */
UCLASS()
class GASCOURSE_API AGAS_PlayerState : public APlayerState,public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	//创建ASC
	AGAS_PlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const;
private:
	UPROPERTY(VisibleAnywhere,Category="Crash|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	//添加属性集
	TObjectPtr<UAttributeSet>Attribute;
};
