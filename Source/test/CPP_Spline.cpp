// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_Spline.h"

// Constructor

ACPP_Spline::ACPP_Spline() : count{}
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Создаем SplineComponent и делаем его корневым
	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("FromCode"));
	RootComponent = SplineComponent; // Делаем сплайн корневым компонентом
	
}


// Called when the game starts or when spawned
void ACPP_Spline::BeginPlay()
{
	Super::BeginPlay();

	double distance = SplineComponent->GetSplineLength();
	double length = distance / count;

	ACPP_Actor* PrevActor = nullptr;
	ACPP_Actor* SpawnedActor = nullptr;


	for (int i = 1; i <= count; i++) {

		//Регистрируем место появления нового объекта вдоль сплайна
		auto location = SplineComponent->GetLocationAtDistanceAlongSpline(length * i, ESplineCoordinateSpace::World);

		//Сохраняем указатель на созданный объект
		SpawnedActor = GetWorld()->SpawnActor<ACPP_Actor>(ActorClassToSpawn, location, FRotator::ZeroRotator);

		//Записывыем значения prev текущего и next предыдущего объектов
		SpawnedActor->prev = PrevActor;
		if (PrevActor)
			PrevActor->next = SpawnedActor;


		PrevActor = SpawnedActor;
	}


}

// Called every frame

void ACPP_Spline::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

