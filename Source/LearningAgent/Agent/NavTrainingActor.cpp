#include "NavTrainingActor.h"

#include "AgentInteractor.h"
#include "LearningAgentsManager.h"
#include "LearningAgentsInteractor.h"
#include "LearningAgentsPolicy.h"
#include "LearningAgentsCritic.h"
#include "LearningAgentsTrainingEnvironment.h"
#include "NavArena.h"
#include "NavTrainer.h"
#include "NavAgent.h"
#include "Kismet/GameplayStatics.h"

ANavTrainingActor::ANavTrainingActor()
{
	PrimaryActorTick.bCanEverTick = true;
	Manager = CreateDefaultSubobject<ULearningAgentsManager>(TEXT("Manager"));

	InteractorClass             = UAgentInteractor::StaticClass();
	TrainingEnvironmentClass    = UNavTrainer::StaticClass();
	PolicyClass                 = ULearningAgentsPolicy::StaticClass();
	CriticClass                 = ULearningAgentsCritic::StaticClass();
	PPOTrainerClass             = ULearningAgentsPPOTrainer::StaticClass();
}

void ANavTrainingActor::BeginPlay()
{
	Super::BeginPlay();
	
	TArray<AActor*> Arenas;
	UGameplayStatics::GetAllActorsOfClass(this, ANavArena::StaticClass(), Arenas);
	for (AActor* A : Arenas)
	{
		if (ANavAgent* Agent = Cast<ANavArena>(A)->SpawnAgent())
		{
			Manager->AddAgent(Agent);
			
			UE_LOG(LogTemp, Log, TEXT("Spawn: %s | AutoPossessAI=%d | Controller=%s"),
			*Agent->GetClass()->GetName(), (int32)Agent->AutoPossessAI, *GetNameSafe(Agent->GetController()));
		}
	}
	
	if (Manager->GetAgentNum() == 0) 
	{
		UE_LOG(LogTemp, Error, TEXT("Aucun agent : AgentClass renseignée dans les arenas ?"));
		return;
	}
	
	Interactor = ULearningAgentsInteractor::MakeInteractor(Manager, InteractorClass); 
	Policy = ULearningAgentsPolicy::MakePolicy(Manager, Interactor, PolicyClass, TEXT("Policy"),
		EncoderNeuralNetworkAsset, PolicyNeuralNetworkAsset, DecoderNeuralNetworkAsset, bReinitializeEncoderNetwork, 
		bReinitializePolicyNetwork, bReinitializeDecoderNetwork);
	Critic = ULearningAgentsCritic::MakeCritic(Manager, Interactor, Policy, CriticClass, TEXT("Critic"), 
		CriticNeuralNetworkAsset, bReinitializeCriticNetwork); 
	TrainingEnvironment = ULearningAgentsTrainingEnvironment::MakeTrainingEnvironment(Manager, TrainingEnvironmentClass); 
	Communicator = ULearningAgentsCommunicatorLibrary::MakeSharedMemoryCommunicator(
		ULearningAgentsCommunicatorLibrary::SpawnSharedMemoryTrainingProcess(Settings, CommSettings), Settings); 
	
	PPOTrainer = ULearningAgentsPPOTrainer::MakePPOTrainer(Manager, Interactor, TrainingEnvironment
		, Policy, Critic, Communicator, PPOTrainerClass, TEXT("PPOTrainer"), TrainerSettings); 
	
	UE_LOG(LogTemp, Log, TEXT("Interactor=%s Policy=%s Critic=%s Env=%s PPO=%s"),
	*GetNameSafe(Interactor), *GetNameSafe(Policy), *GetNameSafe(Critic),
	*GetNameSafe(TrainingEnvironment), *GetNameSafe(PPOTrainer));
}

void ANavTrainingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bRunInference)
	{
		if (Policy)
		{
			Policy->RunInference();
		}
	}
	else
	{
		if (PPOTrainer)
		{
			PPOTrainer->RunTraining(TrainingSettings, GameSettings);
		}
	}
}

