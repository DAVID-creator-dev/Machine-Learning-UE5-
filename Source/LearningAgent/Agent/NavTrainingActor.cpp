#include "NavTrainingActor.h"

#include "LearningAgentsInteractor.h"
#include "LearningAgentsPolicy.h"
#include "LearningAgentsCritic.h"
#include "LearningAgentsTrainingEnvironment.h"

ANavTrainingActor::ANavTrainingActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ANavTrainingActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void ANavTrainingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

