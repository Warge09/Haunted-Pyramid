// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"

#include "Enemy/EnemyCharacter.h"
#include "Public/Player/PlayerFearComponent.h"
#include "Public/Equipment/Flashlight.h"
#include "Public/Equipment/EquipmentList.h"

#include "PlayerCharacter.generated.h"


class UPlayerFearComponent;
class UEquipmentList;
class AFlashlight;
class AEnemyCharacter;


UCLASS()
class HAUNTEDPYRAMID_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> FlashlightToggleAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UInputAction> EquipAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fear")
	TObjectPtr<UPlayerFearComponent> PlayerFearComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flashlight")
	TObjectPtr<AFlashlight> FlashlightComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) 
	TObjectPtr<UEquipmentList> EquipmentListComponent;

	/*UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Equipment")
	TObjectPtr<UEquipmentList> EquipmentListComponent; */

	float SprintSpeed = 1200.f; // Sprinting speed
	float StaminaAmount = 100.f;
	float StaminaDrainRate = 5.f; // Stamina drain rate per second
	float StaminaRecoveryRate = 10.f; // Stamina recovery rate per second

	// float FearLevel = 50.0f;
	bool bIsSprinting = false; 

	bool bHasBeenPressed = false;

	FTimerHandle SprintTimerHandle;

private:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	bool bIsCrouching = false;

public:

	// Input functions
	void Move(const FInputActionValue& Value);
	void PerformCrouch(const FInputActionValue& Value);
	void StopCrouching();
	void Look(const FInputActionValue& Value);
	void Sprint(const FInputActionValue& Value);
	void StopSprinting();
	void Jump();
	void StopJumping();

	UFUNCTION()
	void OnEquipmentSpawned(AActor* Item);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	float Health = 100.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void PossessedBy(AController* NewController) override;

};
