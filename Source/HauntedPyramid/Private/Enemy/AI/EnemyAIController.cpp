// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/EnemyAIController.h"
#include "Kismet/GameplayStatics.h"


AEnemyAIController::AEnemyAIController()
{
	BehaviorTree = CreateDefaultSubobject<UBehaviorTree>(TEXT("BehaviorTree"));
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
//	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
}


void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	RunBehaviorTree(BehaviorTree.Get());

	SetStateAsPassive();

}

void AEnemyAIController::OnTargetPerceptionUpdated(TArray<AActor*> Actor, FAIStimulus Stimulus)
{
	for(AActor* SensedActor : Actor)
	{
		CanSenseActor(SensedActor, EEnemyAISense::Sight, bCanSense, Stimulus);

		if(bCanSense)
		{
			HandleSenseSight(SensedActor);
		}
		
		CanSenseActor(SensedActor, EEnemyAISense::Hearing, bCanSense, Stimulus);

		if(bCanSense)
		{
			HandleSenseHearing(Stimulus.StimulusLocation);
		}
	}
}

void AEnemyAIController::SetStateAsPassive()
{
	BlackboardComponent->SetValueAsEnum(StateKeyName, static_cast<uint8>(EEnemyAIState::Passive));
}

void AEnemyAIController::SetStateAsAttacking(AActor* AttackTarget)
{
	BlackboardComponent->SetValueAsObject(TargetActorKey, AttackTarget);
	BlackboardComponent->SetValueAsEnum(StateKeyName, static_cast<uint8>(EEnemyAIState::Attacking));
}

void AEnemyAIController::SetStateAsInvestigating(FVector InvestigationLocation)
{
	BlackboardComponent->SetValueAsEnum(StateKeyName, static_cast<uint8>(EEnemyAIState::Investigating));
	BlackboardComponent->SetValueAsVector(PointofInterestKeyName, InvestigationLocation);	
}

void AEnemyAIController::CanSenseActor(AActor* Actor, EEnemyAISense Sense, bool bCanSense, FAIStimulus Stimulus)
{
	FActorPerceptionBlueprintInfo info;

	 EnemyPerceptionComponent->GetActorsPerception(Actor, info);

	 for(FAIStimulus lastsensedstimuli : info.LastSensedStimuli)
	 {
		 TSubclassOf<UAISense> SenseClass = UAIPerceptionSystem::GetSenseClassForStimulus(this, Stimulus);

		 if (!SenseClass) return;

		 if (SenseClass->IsChildOf(UAISense_Hearing::StaticClass()))
		 {
			 HandleSenseHearing(Stimulus.StimulusLocation);
		 }
		 else if (SenseClass->IsChildOf(UAISense_Sight::StaticClass()))
		 {
			 HandleSenseSight(Actor);
		 }
	 }
}

void AEnemyAIController::HandleSenseSight(AActor* Actor)
{
	GetCurrentState(AIstate);

	switch (AIstate)
	{
		case EEnemyAIState::Passive:
		case EEnemyAIState::Investigating:
			if (Actor == UGameplayStatics::GetPlayerCharacter(this, 0))
			{
				SetStateAsAttacking(Actor);
			}
	}
}

void AEnemyAIController::HandleSenseHearing(FVector NoiseLocation)
{
	GetCurrentState(AIstate);

	switch (AIstate)
	{
	case EEnemyAIState::Passive:
	case EEnemyAIState::Investigating:
		SetStateAsInvestigating(NoiseLocation);
	}
}

void AEnemyAIController::GetCurrentState(EEnemyAIState& CurrentState)
{
	BlackboardComponent->GetValueAsEnum(StateKeyName);
}


void AEnemyAIController::OnUnPossess()
{
	Super::OnUnPossess();

}