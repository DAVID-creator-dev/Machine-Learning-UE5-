#include "NavArena.h"
#include "NavAgent.h"
#include "Components/StaticMeshComponent.h"

ANavArena::ANavArena()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	GoalMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GoalMarker"));
	GoalMarker->SetupAttachment(RootComponent);
	GoalMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	StartMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StartMarker"));
	StartMarker->SetupAttachment(RootComponent);
	StartMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ANavArena::BeginPlay()
{
	Super::BeginPlay();
	
}

ANavAgent* ANavArena::SpawnAgent()
{
	if (!AgentClass) 
		return nullptr;
	
	FActorSpawnParameters P;
	P.Owner = this;
	P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	const FVector Loc = StartMarker->GetComponentLocation() + FVector(0, 0, SpawnHeight);
	Agent = GetWorld()->SpawnActor<ANavAgent>(AgentClass, FTransform(FRotator::ZeroRotator, Loc), P);
	
	if (Agent) 
		Agent->Arena = this;
	
	return Agent;
}

void ANavArena::ResetEpisode() const
{
	if (!Agent) 
		return; 
	
	const FVector Loc = StartMarker->GetComponentLocation() + FVector(0, 0, SpawnHeight);
	const FTransform T = GetActorTransform();
	Agent->ResetState(T.TransformPosition(Loc)); 
}

FVector ANavArena::GetGoalLocation() const
{
	return GoalMarker ? GoalMarker->GetComponentLocation() : GetActorLocation();
}