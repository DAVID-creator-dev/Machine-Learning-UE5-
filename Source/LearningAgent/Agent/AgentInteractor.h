#pragma once

#include "CoreMinimal.h"
#include "LearningAgentsInteractor.h"
#include "LearningAgentsObservations.h"   
#include "LearningAgentsActions.h"       
#include "AgentInteractor.generated.h"

UCLASS()
class LEARNINGAGENT_API UAgentInteractor : public ULearningAgentsInteractor
{
	GENERATED_BODY()
	
public:
	virtual void SpecifyAgentObservation_Implementation(
		FLearningAgentsObservationSchemaElement& OutObservationSchemaElement,
		ULearningAgentsObservationSchema* InObservationSchema) override;

	virtual void GatherAgentObservation_Implementation(
		FLearningAgentsObservationObjectElement& OutObservationObjectElement,
		ULearningAgentsObservationObject* InObservationObject,
		const int32 AgentId) override;

	virtual void SpecifyAgentAction_Implementation(
		FLearningAgentsActionSchemaElement& OutActionSchemaElement,
		ULearningAgentsActionSchema* InActionSchema) override;

	virtual void PerformAgentAction_Implementation(
		const ULearningAgentsActionObject* InActionObject,
		const FLearningAgentsActionObjectElement& InActionObjectElement,
		const int32 AgentId) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Normalization")
	float ArenaScale = 1600.f;   

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Normalization")
	float MaxSpeedScale = 600.f;
};
