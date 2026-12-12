#include "NavAgentController.h"

#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "NavAgent.h"

void ANavAgentController::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsLocalController() || !MappingContext) 
		return;
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(MappingContext, 0);
		UE_LOG(LogTemp, Warning, TEXT("IMC added"));
	}
}

void ANavAgentController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!ensureMsgf(EIC, TEXT("Enhanced Input Component not set as default"))) 
		return;

	if (IA_Move)
		EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ThisClass::Move);
}

void ANavAgentController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	UE_LOG(LogTemp, Warning, TEXT("Possess %s"), *GetNameSafe(InPawn));
	
	NavAgent = Cast<ANavAgent>(InPawn);
}

void ANavAgentController::OnUnPossess()
{
	Super::OnUnPossess();
	NavAgent = nullptr;
}

void ANavAgentController::Move(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Move %s | Pawn: %s"),
		*Value.ToString(), *GetNameSafe(NavAgent));
	
	if (!NavAgent) 
		return;

	const FVector2D Axis = Value.Get<FVector2D>();
	const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	NavAgent->Move(Forward * Axis.Y + Right * Axis.X, 1.0f);
}

