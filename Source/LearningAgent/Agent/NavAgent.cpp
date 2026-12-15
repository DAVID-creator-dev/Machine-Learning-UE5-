#include "NavAgent.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "NavArena.h"

ANavAgent::ANavAgent()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(FName("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("StaticMesh"));
	StaticMesh->SetupAttachment(RootComponent);
}

void ANavAgent::BeginPlay()
{
	Super::BeginPlay();

}

void ANavAgent::Move(const FVector& Direction, float Speed)
{
    AddMovementInput(Direction, FMath::Clamp(Speed, 0.f, 1.f));
}

void ANavAgent::ResetState(const FVector& Location)
{
	SetActorLocation(Location);
}

FVector ANavAgent::GetCurrentObjective() const
{
	return Arena ? Arena->GetGoalLocation() : GetActorLocation();
}
