#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TaskCharacter.generated.h"

struct FInputActionValue;
class UWidgetComponent;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class ASSIGNMENT_08_API ATaskCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATaskCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera");
	TObjectPtr<USpringArmComponent> SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera");
	TObjectPtr<UCameraComponent> CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="UI")
	TObjectPtr<UWidgetComponent> OverheadWidget;

	UFUNCTION(BlueprintPure, Category="Health")
	int32 GetHealth() const;
	UFUNCTION(BlueprintCallable, Category="Health")
	void AddHealth(float Amount);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement")
	float NormalSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement")
	float SprintMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement")
	float SprintSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health")
	int32 MaxHealth;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Health")
	int32 CurrentHealth;

	UFUNCTION(BlueprintCallable, Category="Health")
	virtual void OnDeath();

	UFUNCTION(BlueprintCallable, Category="UI")
	void UpdateOverHeadHP();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	                         class AController* EventInstigator, AActor* DamageCauser) override;

public:
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UFUNCTION()
	void Move(const FInputActionValue& value);
	UFUNCTION()
	void StartJump(const FInputActionValue& value);
	UFUNCTION()
	void StopJump(const FInputActionValue& value);
	UFUNCTION()
	void Look(const FInputActionValue& value);
	UFUNCTION()
	void StartSprint(const FInputActionValue& value);
	UFUNCTION()
	void StopSprint(const FInputActionValue& value);
	UFUNCTION()
	void Interact(const FInputActionValue& value);

public:
	UPROPERTY()
	TObjectPtr<class ACannonActor> CurrentCannon;
};
