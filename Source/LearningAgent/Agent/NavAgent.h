#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NavAgent.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class ANavArena; 

UCLASS()
class LEARNINGAGENT_API ANavAgent : public ACharacter
{
	GENERATED_BODY()

public:
	ANavAgent();
	virtual void BeginPlay() override;
	
	void Move(const FVector& Direction, float Speed);
	void ResetState(const FVector& Location);
	FVector GetCurrentObjective() const; 

	UPROPERTY()
	ANavArena* Arena = nullptr;
	
protected:
	UPROPERTY(BlueprintReadOnly, VisibleDefaultsOnly, Category = "Agent")
	UCameraComponent* Camera;

	UPROPERTY(BlueprintReadOnly, VisibleDefaultsOnly, Category = "Agent")
	USpringArmComponent* SpringArm;
	
	UPROPERTY(BlueprintReadOnly, VisibleDefaultsOnly, Category = "Agent")
	UStaticMeshComponent* StaticMesh;
};
