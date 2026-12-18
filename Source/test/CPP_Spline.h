// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CPP_Actor.h"
#include "Engine/World.h"
#include "Components/SplineComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPP_Spline.generated.h"





UCLASS()
class TEST_API ACPP_Spline : public AActor
{
	GENERATED_BODY()

public:	
	// Sets default values for this actor's properties
	ACPP_Spline();

	// ќбъ€вл€ем SplineComponent
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spline")
		class USplineComponent* SplineComponent; // ”казатель на компонент сплайна

	// Class Reference (можно задавать в Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defaults")
		TSubclassOf<AActor> ActorClassToSpawn;  // ќграничено только классами Actor и его потомками

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defaults")
		int32 count;  // «начение по умолчанию


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};


