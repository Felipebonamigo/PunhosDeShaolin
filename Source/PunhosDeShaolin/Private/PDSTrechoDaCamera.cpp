// PUNHOS DE SHAOLIN — trecho de câmera. Ver PDSTrechoDaCamera.h.
#include "PDSTrechoDaCamera.h"

#include "Components/BoxComponent.h"

APDSTrechoDaCamera::APDSTrechoDaCamera()
{
    PrimaryActorTick.bCanEverTick = false;
    Caixa = CreateDefaultSubobject<UBoxComponent>(TEXT("Caixa"));
    Caixa->InitBoxExtent(FVector(500.f, 400.f, 200.f));
    Caixa->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Caixa->ShapeColor = FColor(80, 200, 255);
    RootComponent = Caixa;
    SetActorHiddenInGame(true);
}
