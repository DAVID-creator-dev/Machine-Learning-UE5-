#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LearningAgentCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;

UCLASS()
class LEARNINGAGENT_API ALearningAgentCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ALearningAgentCharacter();
	
	void Move(FVector MovementInput); 

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly, VisibleDefaultsOnly, Category = "Agent")
	UCameraComponent* Camera;

	UPROPERTY(BlueprintReadOnly, VisibleDefaultsOnly, Category = "Agent")
	USpringArmComponent* SpringArm;
	
	UPROPERTY(BlueprintReadOnly, VisibleDefaultsOnly, Category = "Agent")
	UStaticMeshComponent* StaticMesh;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
