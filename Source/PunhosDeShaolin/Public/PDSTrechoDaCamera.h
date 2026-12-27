// PUNHOS DE SHAOLIN — trecho de câmera da fase (Nucleo/PDSCamera.h, bíblia seção 3: "trilhos por trecho"). Uma
// caixa posta no mapa ao longo do caminho: enquanto o ponto que a câmera olha passa por ela, a câmera do grupo
// soma a distância, a inclinação e o desvio de lado do trecho, misturando nas bordas (400 cm). Só a extensão da
// caixa no eixo da fase conta; a altura e a largura são para ver no editor.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSTrechoDaCamera.generated.h"

class UBoxComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSTrechoDaCamera : public AActor
{
    GENERATED_BODY()

public:
    APDSTrechoDaCamera();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Câmera")
    TObjectPtr<UBoxComponent> Caixa;

    // Cm a mais de distância (negativo aproxima: um corredor apertado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float DistanciaExtra = 0.f;

    // Graus a mais para baixo (negativo olha mais de cima: um pátio largo; positivo, mais de lado: uma ponte).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float InclinacaoExtra = 0.f;

    // Cm de lado: negativo mostra mais o fundo do cenário, positivo mais a frente. A câmera fica à direita da seta do
    // diretor olhando para a esquerda, então o fundo é o lado esquerdo da seta.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float LadoExtra = 0.f;

    // Graus para a frente do caminho: positivo mostra o que vem adiante (uma descida, um portão). Na arena trancada não vale.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera", meta = (ClampMin = "-60", ClampMax = "90"))
    float GiroExtra = 0.f;

    // Graus: o passeio não vira a câmera mais que isto aqui. Menor, a parede do fundo fica à vista.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera", meta = (ClampMin = "0", ClampMax = "90"))
    float GiroMaximo = 90.f;

    // Cm no eixo do caminho. Com o fim maior que o começo, valem estes no lugar da extensão da caixa: no caminho com
    // curva, uma caixa comprida não acompanha o trecho.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float InicioNoEixo = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float FimNoEixo = 0.f;
};
