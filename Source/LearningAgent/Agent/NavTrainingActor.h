// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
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
	
	ANavTrainingActor();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere) TObjectPtr<ULearningAgentsManager> Manager;

	UPROPERTY(EditAnywhere) 
	TSubclassOf<ULearningAgentsInteractor> InteractorClass; 
	UPROPERTY(EditAnywhere) 
	TSubclassOf<ULearningAgentsTrainingEnvironment> TrainerClass;    
	
	UPROPERTY(Transient) 
	TObjectPtr<ULearningAgentsInteractor> Interactor;
	UPROPERTY(Transient) 
	TObjectPtr<ULearningAgentsPolicy> Policy;
	UPROPERTY(Transient)
	TObjectPtr<ULearningAgentsCritic> Critic;
	UPROPERTY(Transient)
	TObjectPtr<ULearningAgentsTrainingEnvironment> Trainer;
};
