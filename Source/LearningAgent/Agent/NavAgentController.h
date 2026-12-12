#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NavAgentController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class ANavAgent; 

UCLASS()
class LEARNINGAGENT_API ANavAgentController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	
	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category ="Input")
	TObjectPtr<UInputMappingContext> MappingContext; 
	
	UPROPERTY(EditAnywhere, Category ="Input")
	TObjectPtr<UInputAction> IA_Move;
	
	/** Agent */
	UPROPERTY()
	TObjectPtr<ANavAgent> NavAgent;
	
	/** Enhanced Input functions */	
	void Move(const FInputActionValue& Value); 

private:
	
};
