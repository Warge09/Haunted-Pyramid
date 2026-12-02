// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AIPerceptionSystem.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"

#include "../EnemyCharacter.h"

#include "EnemyAIController.generated.h"

UENUM(BlueprintType)
enum class EEnemyAISense : uint8
{
	None UMETA(DisplayName = "NONE"),
	Sight UMETA(DisplayName = "Sight"),
	Hearing UMETA(DisplayName = "Hearing")
};

UENUM(BlueprintType)
enum class EEnemyAIState : uint8
{
	Passive UMETA(DisplayName = "Passive"),
	Attacking UMETA(DisplayName = "Attacking"),
	Investigating UMETA(DisplayName = "Investigating"),
	Hidden UMETA(DisplayName = "Hidden"),
	Retreating UMETA(DisplayName = "Retreating"),
	Gone UMETA(DisplayName = "Gone")
};

/**
 * 
 */
UCLASS()
class HAUNTEDPYRAMID_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

	void SetStateAsPassive();
	void SetStateAsAttacking(AActor* AttackTarget);
	void SetStateAsInvestigating(FVector InvestigationLocation);
	void CanSenseActor(AActor* Actor, EEnemyAISense Sense, bool bCanSense, FAIStimulus Stimulus);
	void HandleSenseSight(AActor* Actor);
	void HandleSenseHearing(FVector NoiseLocation);
	void GetCurrentState(EEnemyAIState& CurrentState);

	EEnemyAIState AIstate;


protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<AEnemyCharacter> EnemyCharacter;

private:
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> EnemyPerceptionComponent; 

	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UBlackboardComponent> BlackboardComponent;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;


	void OnTargetPerceptionUpdated(TArray<AActor*> Actor, FAIStimulus Stimulus);
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	bool bCanSense;

	FName TargetActorKey = "AttackTarget";
	FName StateKeyName = "State";
	FName PointofInterestKeyName = "PointOfInterest";

};
