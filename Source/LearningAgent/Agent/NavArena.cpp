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
	
	FVector Loc = bIsRandom ? GetValidSpawnLocation() : StartMarker->GetComponentLocation();  
	Loc += FVector(0, 0, SpawnHeight);
	
	Agent = GetWorld()->SpawnActor<ANavAgent>(AgentClass, FTransform(FRotator::ZeroRotator, Loc), P);
	
	if (Agent) 
		Agent->Arena = this;
	
	return Agent;
}

void ANavArena::ResetEpisode() const
{
	if (!Agent) 
		return; 
	
	FVector Loc = bIsRandom ? GetValidSpawnLocation() : StartMarker->GetComponentLocation();  
	Loc += FVector(0, 0, SpawnHeight);
	
	const FTransform T = GetActorTransform();
	Agent->ResetState(T.TransformPosition(Loc)); 
}

FVector ANavArena::GetGoalLocation() const
{
	return GoalMarker ? GoalMarker->GetComponentLocation() : GetActorLocation();
}

FVector ANavArena::GetValidSpawnLocation(float MinRadius) const
{
	FVector Center = GetActorLocation(); 
	
	FVector Extent(HalfExtent - 50, HalfExtent - 50, 0.0f); 
	FBox SpawnBox(Center - Extent, Center + Extent);

	for (int32 Attempt = 0; Attempt < 25; ++Attempt)
	{
		FVector Candidate = FMath::RandPointInBox(SpawnBox);
		if (FVector::Dist2D(Center, Candidate) >= MinRadius) 
		{
			return Candidate;
		}
	}

	return Center + FVector(MinRadius, 0.0f, 0.0f);
}