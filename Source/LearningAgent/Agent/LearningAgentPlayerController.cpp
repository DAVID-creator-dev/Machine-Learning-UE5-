#include "LearningAgentPlayerController.h"

#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "LearningAgentCharacter.h"

void ALearningAgentPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("BeginPlay | Local: %d | LP: %s | IMC: %s"),
		IsLocalController(),
		*GetNameSafe(GetLocalPlayer()),
		*GetNameSafe(MappingContext));

	if (!IsLocalController() || !MappingContext) 
		return;
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(MappingContext, 0);
		UE_LOG(LogTemp, Warning, TEXT("IMC added"));
	}
}

void ALearningAgentPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent);
	if (!ensureMsgf(EIC, TEXT("Enhanced Input Component not set as default"))) return;

	if (IA_Move)
		EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ThisClass::Move);
}

void ALearningAgentPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	UE_LOG(LogTemp, Warning, TEXT("Possess %s"), *GetNameSafe(InPawn));
	
	LearningAgentCharacter = Cast<ALearningAgentCharacter>(InPawn);
}

void ALearningAgentPlayerController::OnUnPossess()
{
	Super::OnUnPossess();
	LearningAgentCharacter = nullptr;
}

void ALearningAgentPlayerController::Move(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Move %s | Pawn: %s"),
		*Value.ToString(), *GetNameSafe(LearningAgentCharacter));
	
	if (!LearningAgentCharacter) 
		return;

	const FVector2D Axis = Value.Get<FVector2D>();
	const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f);

	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	LearningAgentCharacter->Move(Forward * Axis.Y + Right * Axis.X);
}
