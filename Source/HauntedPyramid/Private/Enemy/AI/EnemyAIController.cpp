// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/EnemyAIController.h"
#include "Kismet/GameplayStatics.h"


AEnemyAIController::AEnemyAIController()
{
	BehaviorTree = CreateDefaultSubobject<UBehaviorTree>(TEXT("BehaviorTree"));
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
}


void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	if (!PerceptionComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("PerceptionComponent is not valid"));
		return;
	}

	if (!BlackboardComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("BlackboardComponent is not valid"));
		return;
	}

	if (!BehaviorTree)
	{
		UE_LOG(LogTemp, Warning, TEXT("BehaviorTree is not valid"));
		return;
	}

	
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!BlackboardComponent->IsValidKey(BlackboardComponent->GetKeyID(StateKeyName)))
	{
		UE_LOG(LogTemp, Warning, TEXT("StateKeyName is not valid"));
		return;
	}

	RunBehaviorTree(BehaviorTree.Get());
	
	SetStateAsPassive();

}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	CanSenseActor(Actor, EEnemyAISense::Sight, bCanSensePlayer, Stimulus);

		if(bCanSensePlayer)
		{
			HandleSenseSight(Actor);
		}
		
		CanSenseActor(Actor, EEnemyAISense::Hearing, bCanSensePlayer, Stimulus);

		if(bCanSensePlayer)
		{
			HandleSenseHearing(Stimulus.StimulusLocation);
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

	 PerceptionComponent->GetActorsPerception(Actor, info);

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

EEnemyAIState AEnemyAIController::GetCurrentState()
{
	if (!BlackboardComponent)
	{
		return EEnemyAIState::Passive;
	}

	return static_cast<EEnemyAIState>(BlackboardComponent->GetValueAsEnum(StateKeyName));
}

void AEnemyAIController::HandleSenseSight(AActor* Actor)
{
	switch (GetCurrentState())
	{
		case EEnemyAIState::Passive:
		case EEnemyAIState::Investigating:
			if (Actor == UGameplayStatics::GetPlayerCharacter(this, 0))
			{
				SetStateAsAttacking(Actor);
				break;
			}
	}
}

void AEnemyAIController::HandleSenseHearing(FVector NoiseLocation)
{
	switch (GetCurrentState())
	{
	case EEnemyAIState::Passive:
	case EEnemyAIState::Investigating:
		SetStateAsInvestigating(NoiseLocation);
		break;
	}
}

void AEnemyAIController::OnUnPossess()
{
	Super::OnUnPossess();

}