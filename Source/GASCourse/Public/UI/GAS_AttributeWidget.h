// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "GAS_AttributeWidget.generated.h"

/**
 * 
 */
UCLASS()
class GASCOURSE_API UGAS_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	//描述属性
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Crash|Attributes")
	FGameplayAttribute Attribute;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Crash|Attributes")
	FGameplayAttribute MaxAttribute;


	void OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, UGAS_AttributeSet* AttributeSet);
	bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="On Attribute Change"))
	void BP_OnAttributeChange(float NewValue, float NewMaxValue);
};
