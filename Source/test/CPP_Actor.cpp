// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_Actor.h"


// Constructor
ACPP_Actor::ACPP_Actor() : next{ nullptr }, prev{ nullptr }
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Mesh initialization
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	
	// Включаем коллизии
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshComponent->SetCollisionObjectType(ECC_WorldDynamic);
	MeshComponent->SetGenerateOverlapEvents(true);
	
	// Регистрируем обработчик события Hit
	MeshComponent->OnComponentHit.AddDynamic(this, &ACPP_Actor::OnMeshHit);
	

}

// Called when the game starts or when spawned
void ACPP_Actor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACPP_Actor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void ACPP_Actor::OnMeshHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{

	ChangeColorForOneSecond();


	if (this->next != nullptr) {
		
		FTimerHandle TimerHandle1;
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle1,
			this->next,
			&ACPP_Actor::NextChainProcessor,
			1.0f, // Задержка в секундах
			false // Не повторять
		);
		
	}
	
	if (this->prev != nullptr) {
		
		FTimerHandle TimerHandle2;
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle2,
			this->prev,
			&ACPP_Actor::PrevChainProcessor,
			1.0f, // Задержка в секундах
			false // Не повторять
		);
	}

}


void ACPP_Actor::SetColor(FLinearColor NewColor)
{
	UMaterialInstanceDynamic* MID = MeshComponent->CreateDynamicMaterialInstance(0);
	if (MID)
	{
			MID->SetVectorParameterValue("Color", NewColor);
	}

}




void ACPP_Actor::ChangeColorForOneSecond()
{

	if (!this)
		return;

	// Меняем цвет на красный
	SetColor(FLinearColor::Red);

	FTimerHandle TimerHandle;

	//Регистрируем повторный запуск функции SetColor c параметром FLinearColor::Gray - возвращаем цвет по умолчанию
	FTimerDelegate TimerDel;
	TimerDel.BindUObject(
		this,                        // Объект-владелец (this)
		&ACPP_Actor::SetColor,       // Метод для вызова
		FLinearColor::Gray           // Параметр (серый цвет)
	);


	//Запускаем таймер
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		TimerDel,
		1.0f, // Задержка в секундах
		false // Не повторять
	);


}



void ACPP_Actor::NextChainProcessor() {
	if (!this)
		return;

	ChangeColorForOneSecond();
	

	if (this->next != nullptr) {
			FTimerHandle TimerHandle1;
			GetWorld()->GetTimerManager().SetTimer(
				TimerHandle1,
				this->next,
				&ACPP_Actor::NextChainProcessor,
				1.0f, // Задержка в секундах
				false // Не повторять
			);
	}

}

void ACPP_Actor::PrevChainProcessor() {
	if (!this)
		return;
	ChangeColorForOneSecond();

	if (this->prev != nullptr) {
			FTimerHandle TimerHandle1;
			GetWorld()->GetTimerManager().SetTimer(
				TimerHandle1,
				this->prev,
				&ACPP_Actor::PrevChainProcessor,
				1.0f, // Задержка в секундах
				false // Не повторять
			);
	}
}


