#include "LearningAgentCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

ALearningAgentCharacter::ALearningAgentCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(FName("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("StaticMesh"));
	StaticMesh->SetupAttachment(RootComponent);
}

void ALearningAgentCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void ALearningAgentCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALearningAgentCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
}

void ALearningAgentCharacter::Move(FVector MovementDirection)
{
	AddMovementInput(MovementDirection);	
}
