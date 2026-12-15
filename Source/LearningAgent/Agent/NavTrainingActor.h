#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearningAgentsTrainer.h" 
#include "LearningAgentsCommunicator.h"
#include "LearningAgentsNeuralNetwork.h"
#include "LearningAgentsPPOTrainer.h"
#include "NavTrainingActor.generated.h"

class ULearningAgentsInteractor; 
class ULearningAgentsTrainingEnvironment;
class ULearningAgentsCritic;
class ULearningAgentsPolicy;
class ULearningAgentsManager; 

UCLASS()
class LEARNINGAGENT_API ANavTrainingActor : public AActor
{
	GENERATED_BODY()
	
public:
	ANavTrainingActor();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere) 
	ULearningAgentsManager* Manager;

	UPROPERTY(EditAnywhere)
	FLearningAgentsTrainerProcessSettings Settings;
	UPROPERTY(EditAnywhere)
	FLearningAgentsSharedMemoryCommunicatorSettings CommSettings;
	UPROPERTY(EditAnywhere)
	FLearningAgentsPPOTrainerSettings TrainerSettings;
	UPROPERTY(EditAnywhere)
	FLearningAgentsPPOTrainingSettings TrainingSettings;
	UPROPERTY(EditAnywhere)
	FLearningAgentsTrainingGameSettings GameSettings;
	UPROPERTY(EditAnywhere)
	FLearningAgentsCommunicator Communicator; 
	
	UPROPERTY(EditAnywhere) 
	TSubclassOf<ULearningAgentsInteractor> InteractorClass; 
	UPROPERTY(EditAnywhere) 
	TSubclassOf<ULearningAgentsTrainingEnvironment> TrainingEnvironmentClass;   
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULearningAgentsPolicy> PolicyClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULearningAgentsCritic> CriticClass;
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULearningAgentsPPOTrainer> PPOTrainerClass; 
	
	UPROPERTY(EditAnywhere) 
	ULearningAgentsNeuralNetwork* EncoderNeuralNetworkAsset; 
	UPROPERTY(EditAnywhere) 
	ULearningAgentsNeuralNetwork* PolicyNeuralNetworkAsset; 
	UPROPERTY(EditAnywhere) 
	ULearningAgentsNeuralNetwork* DecoderNeuralNetworkAsset; 
	UPROPERTY(EditAnywhere) 
	ULearningAgentsNeuralNetwork* CriticNeuralNetworkAsset;
	
	UPROPERTY(EditAnywhere)
	bool bRunInference = false; 
	UPROPERTY(EditAnywhere)
	bool bReinitializeCriticNetwork = true; 
	UPROPERTY(EditAnywhere)
	bool bReinitializePolicyNetwork = true;
	UPROPERTY(EditAnywhere)
	bool bReinitializeEncoderNetwork = true; 
	UPROPERTY(EditAnywhere)
	bool bReinitializeDecoderNetwork = true; 
	
	UPROPERTY(Transient) 
	ULearningAgentsInteractor* Interactor;
	UPROPERTY(Transient) 
	ULearningAgentsPolicy* Policy;
	UPROPERTY(Transient)
	ULearningAgentsCritic* Critic;
	UPROPERTY(Transient)
	ULearningAgentsTrainingEnvironment* TrainingEnvironment;
	UPROPERTY(Transient)
	ULearningAgentsPPOTrainer* PPOTrainer;
};
