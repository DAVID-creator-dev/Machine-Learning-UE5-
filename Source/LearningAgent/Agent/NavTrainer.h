#pragma once

#include "CoreMinimal.h"
#include "LearningAgentsTrainingEnvironment.h"
#include "NavTrainer.generated.h"

UCLASS()
class LEARNINGAGENT_API UNavTrainer : public ULearningAgentsTrainingEnvironment
{
	GENERATED_BODY()

public:
	virtual void GatherAgentReward_Implementation(float& OutReward, const int32 AgentId) override;
	virtual void GatherAgentCompletion_Implementation(ELearningAgentsCompletion& OutCompletion, const int32 AgentId) override;
	virtual void ResetAgentEpisode_Implementation(const int32 AgentId) override;
	
	UPROPERTY(EditAnywhere) 
	float GoalRadius = 80.f;
	UPROPERTY(EditAnywhere) 
	float ProgressScale = 1.f;
	UPROPERTY(EditAnywhere) 
	float GoalBonus = 1.f;
	UPROPERTY(EditAnywhere)
	float StepPenalty = 0.0005f;
	UPROPERTY(EditAnywhere)
	float OutOfBoundsPenalty = -1.5f;
	UPROPERTY(EditAnywhere)
	float KillZ = -200.f; 
	
private:
	float DistToObjective(const class ANavAgent* NavAgent); 
	bool IsOutOfBounds(const ANavAgent* NavAgent) const;  
	TMap<int32, float> PrevDist;
};
