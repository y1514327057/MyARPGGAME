// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Components/WidgetComponent.h"
#include "GAS_WidgetComponent.generated.h"


class UGAS_AttributeSet;
class UGAS_AbilitySystemComponent;
class UAttributeSet;
class UAbilitySystemComponent;
class AGAS_BaseCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GASCOURSE_API UGAS_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:

protected:
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere)
	TMap<FGameplayAttribute, FGameplayAttribute> AttributeMap;

private:
	TWeakObjectPtr<AGAS_BaseCharacter> CrashCharacter;
	TWeakObjectPtr<UGAS_AbilitySystemComponent> AbilitySystemComponent;
	TWeakObjectPtr<UGAS_AttributeSet> AttributeSet;

	void InitAbilitySystemData();
	bool IsASCInitialized() const;
	void InitializeAttributeDelegete();


	void BindWidgetToAttributeChanges(UWidget* WidgetObject,
	                                  const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

	//收到事件后的执行函数
	UFUNCTION()
	void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS);

	UFUNCTION()
	void BindToAttributeChanges();
};
