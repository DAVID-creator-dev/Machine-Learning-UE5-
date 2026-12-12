#include "AgentInteractor.h"

#include "NavAgent.h"

void UAgentInteractor::SpecifyAgentObservation_Implementation(
	FLearningAgentsObservationSchemaElement& OutObservationSchemaElement,
	ULearningAgentsObservationSchema* InObservationSchema)
{
	Super::SpecifyAgentObservation_Implementation(OutObservationSchemaElement, InObservationSchema); 
	
	OutObservationSchemaElement = ULearningAgentsObservations::SpecifySetObservation(InObservationSchema,
		ULearningAgentsObservations::SpecifyStructObservationFromArrayViews(InObservationSchema,
			{
				TEXT("TargetRel"),
				TEXT("Velocity"),
			},
			{
				ULearningAgentsObservations::SpecifyLocationObservation(InObservationSchema, ArenaScale),
				ULearningAgentsObservations::SpecifyVelocityObservation(InObservationSchema, MaxSpeedScale)
			}),
		10);
}

void UAgentInteractor::GatherAgentObservation_Implementation(
	FLearningAgentsObservationObjectElement& OutObservationObjectElement,
	ULearningAgentsObservationObject* InObservationObject, const int32 AgentId)
{
	Super::GatherAgentObservation_Implementation(OutObservationObjectElement, InObservationObject, AgentId);
	
	ANavAgent* NavAgent = Cast<ANavAgent>(GetAgent(AgentId));
	if (!NavAgent)
		return; 
	
	const FTransform AgentFrame(FQuat::Identity, NavAgent->GetActorLocation());
	
	OutObservationObjectElement = ULearningAgentsObservations::MakeSetObservation(
		InObservationObject, 
		{
			ULearningAgentsObservations::MakeStructObservation(
				InObservationObject, 
				{
					{ TEXT("TargetRel"), ULearningAgentsObservations::MakeLocationObservation(InObservationObject, 
						NavAgent->GetCurrentObjective(), AgentFrame) },
					{ TEXT("Velocity"), ULearningAgentsObservations::MakeVelocityObservation(InObservationObject, 
						NavAgent->GetVelocity()) }
				}
			)
		}
	);
}

void UAgentInteractor::SpecifyAgentAction_Implementation(
	FLearningAgentsActionSchemaElement& OutActionSchemaElement,
	ULearningAgentsActionSchema* InActionSchema)
{
	Super::SpecifyAgentAction_Implementation(OutActionSchemaElement, InActionSchema);
    
	TMap<FName, FLearningAgentsActionSchemaElement> Elements = {
		{ 
			TEXT("Move"), 
			ULearningAgentsActions::SpecifyStructAction(
				InActionSchema, 
				{
					{ TEXT("Direction"), ULearningAgentsActions::SpecifyDirectionAction(InActionSchema) },
					{ TEXT("Velocity"), ULearningAgentsActions::SpecifyFloatAction(InActionSchema, 1.0f) }
				}
			)
		}
	};

	OutActionSchemaElement = ULearningAgentsActions::SpecifyExclusiveUnionAction(
		InActionSchema, 
		Elements, 
		TMap<FName, float>()
	); 
}

void UAgentInteractor::PerformAgentAction_Implementation(const ULearningAgentsActionObject* InActionObject,
                                                         const FLearningAgentsActionObjectElement&
                                                         InActionObjectElement, const int32 AgentId)
{
	Super::PerformAgentAction_Implementation(InActionObject, InActionObjectElement, AgentId);

	ANavAgent* NavAgent = Cast<ANavAgent>(GetAgent(AgentId));
	if (!NavAgent) 
		return; 

	TMap<FName, FLearningAgentsActionObjectElement> Parts;
	ULearningAgentsActions::GetStructAction(Parts, InActionObject, InActionObjectElement);

	FVector Dir = FVector::ZeroVector;
	float Speed = 0.f;
	ULearningAgentsActions::GetDirectionAction(Dir, InActionObject, Parts.FindRef(TEXT("Direction")));
	ULearningAgentsActions::GetFloatAction(Speed, InActionObject, Parts.FindRef(TEXT("Speed")));

	Dir.Z = 0.f;
	NavAgent->Move(Dir.GetSafeNormal(), FMath::Clamp(Speed, 0.f, 1.f));
}
