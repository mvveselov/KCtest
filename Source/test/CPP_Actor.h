// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "CPP_Actor.generated.h"



UCLASS()
class TEST_API ACPP_Actor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACPP_Actor();
	// Объявляем компонент меша (видимый в Blueprint)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		UStaticMeshComponent* MeshComponent; // Указатель на компонент

	// Функция для изменения цвета
	UFUNCTION(BlueprintCallable)
	void SetColor(FLinearColor NewColor);


	UFUNCTION(BlueprintCallable)
	void ChangeColorForOneSecond();

	ACPP_Actor* GetReferenceToSelf() {
		return this;
	}

	//Create pointers to neighbors
	ACPP_Actor* next;
	ACPP_Actor* prev;

protected:
	
	
	// Обработчик события Hit
	UFUNCTION()
		void OnMeshHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
			FVector NormalImpulse, const FHitResult& Hit);
			

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void NextChainProcessor();
	void PrevChainProcessor();


private:
//	FTimerHandle TimerHandle;
	//bool isOn;
	//bool wasLighted;


};
