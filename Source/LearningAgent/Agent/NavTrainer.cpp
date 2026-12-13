#include "NavTrainer.h"

#include "NavAgent.h"
#include "NavArena.h"
#include "LearningAgentsRewards.h"

void UNavTrainer::GatherAgentReward_Implementation(float& OutReward, const int32 AgentId)
{
	ANavAgent* NavAgent = Cast<ANavAgent>(GetAgent(AgentId));
	if (!NavAgent || !NavAgent->Arena)
		return;
	
	float Distance = DistToObjective(NavAgent);
	float& Prev = PrevDist.FindOrAdd(AgentId, Distance);
	
	float Reward = (Prev - Distance) / NavAgent->Arena->HalfExtent * ProgressScale - StepPenalty; 
	if (Distance < GoalRadius)
		Reward += GoalBonus; 
	
	if (IsOutOfBounds(NavAgent))
		Reward -= OutOfBoundsPenalty;
	
	Prev = Distance; 
	OutReward = Reward;
}

void UNavTrainer::GatherAgentCompletion_Implementation(ELearningAgentsCompletion& OutCompletion, const int32 AgentId)
{
	OutCompletion = ELearningAgentsCompletion::Running; 
	
	ANavAgent* NavAgent = Cast<ANavAgent>(GetAgent(AgentId));
	if (!NavAgent)
		return;
	
	if (IsOutOfBounds(NavAgent) || DistToObjective(NavAgent) < GoalRadius)
		OutCompletion = ELearningAgentsCompletion::Termination;
}

void UNavTrainer::ResetAgentEpisode_Implementation(const int32 AgentId)
{
	ANavAgent* NavAgent = Cast<ANavAgent>(GetAgent(AgentId));
	if (!NavAgent || !NavAgent->Arena)
		return;
	
	NavAgent->Arena->ResetEpisode(); 
	PrevDist.Add(AgentId, DistToObjective(NavAgent)); 
}

float UNavTrainer::DistToObjective(const ANavAgent* NavAgent)
{
	return FVector::Dist2D(NavAgent->GetActorLocation(), NavAgent->GetCurrentObjective()); 
}

bool UNavTrainer::IsOutOfBounds(const ANavAgent* NavAgent) const
{
	const FVector L = NavAgent->Arena->GetActorTransform().InverseTransformPosition(NavAgent->GetActorLocation());
	const float H = NavAgent->Arena->HalfExtent;
	return FMath::Abs(L.X) > H || FMath::Abs(L.Y) > H || L.Z < KillZ;
}