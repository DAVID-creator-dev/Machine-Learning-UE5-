#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NavArena.generated.h"

class ANavAgent;
class UStaticMeshComponent;

UCLASS()
class LEARNINGAGENT_API ANavArena : public AActor
{
	GENERATED_BODY()

public:
	ANavArena();
	
	void BeginPlay() override;

	UPROPERTY(EditAnywhere) 
	float HalfExtent = 800.f;
	UPROPERTY(EditAnywhere) 
	float MinStartGoalDist = 300.f;
	UPROPERTY(EditAnywhere) 
	float SpawnHeight = 100.f;   
	UPROPERTY(EditAnywhere) 
	TSubclassOf<ANavAgent> AgentClass;
	
	UPROPERTY(EditAnywhere)
	bool bIsRandom; 
	
	UPROPERTY(VisibleInstanceOnly, Transient)
	TObjectPtr<ANavAgent> Agent;

	ANavAgent* SpawnAgent();
	FVector GetValidSpawnLocation(float MinRadius = 200.0f) const; 
	void ResetEpisode() const;
	FVector GetGoalLocation() const;

protected:
	UPROPERTY(VisibleAnywhere) 
	TObjectPtr<UStaticMeshComponent> GoalMarker;
	UPROPERTY(VisibleAnywhere) 
	TObjectPtr<UStaticMeshComponent> StartMarker;
};