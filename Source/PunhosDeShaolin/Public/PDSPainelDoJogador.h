// PUNHOS DE SHAOLIN — o canto de um jogador na tela da luta: o nome do monge, a vida, o chi, os pontos, as vidas e o
// combo. O desenho é do WBP_PainelDoJogador (filho desta classe, com peças destes nomes).
//
// Quem o faz andar é a tela da luta (UPDSTelaDaLuta): escondido, um widget não tem quadro próprio e não voltaria sozinho
// quando o jogador entrasse.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSBarraQueEspera.h"
#include "PDSPainelDoJogador.generated.h"

class APDSDiretorDaFase;
class APDSLutador;
class UImage;
class UProgressBar;
class UTextBlock;
class UTexture2D;

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSPainelDoJogador : public UUserWidget
{
    GENERATED_BODY()

public:
    // Tudo o que o painel mostra: some junto quando o jogador não tem lutador.
    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UWidget> Faixa;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UProgressBar> Vida;

    // Atrás da vida: o que os últimos golpes tiraram.
    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UProgressBar> Perdida;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UProgressBar> Chi;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UTextBlock> Pontos;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UTextBlock> Vidas;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidget))
    TObjectPtr<UTextBlock> Combo;

    // Pintada na cor do jogador (GetCorDoJogador).
    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidgetOptional))
    TObjectPtr<UImage> Marca;

    // "Aperte Start para entrar", fora da Faixa: pulsa no canto de quem está fora e tem um controle livre para jogar.
    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> Convite;

    // Por cima do chi, que fica parado na Fúria: esvazia com ela.
    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidgetOptional))
    TObjectPtr<UProgressBar> Furia;

    // Os poderes desta fase: parado, para a frente e para trás. Apagado, falta o chi dele (ou o bastão ainda está no ar).
    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidgetOptional))
    TObjectPtr<UImage> Poder1;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidgetOptional))
    TObjectPtr<UImage> Poder2;

    UPROPERTY(BlueprintReadOnly, Category = "Jogador", meta = (BindWidgetOptional))
    TObjectPtr<UImage> Poder3;

    // O desenho de cada poder, por "lutador.golpe". Sem desenho, o lugar dele fica vazio.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jogador")
    TMap<FName, TObjectPtr<UTexture2D>> DesenhosDosPoderes;

    // Jogador: 0 a 3. Hora: tempo real, em segundos. Passou: segundos desde o quadro anterior.
    void Atualizar(int32 Jogador, const APDSDiretorDaFase* Diretor, double Hora, float Passou);

private:
    void Trocar(APDSLutador* Novo, int32 Jogador);
    void Convidar(int32 Jogador, bool bFora, double Hora);
    void MostrarPoderes();

    TWeakObjectPtr<APDSLutador> Lutador;
    TArray<FName> Poderes;
    FPDSBarraQueEspera Barra;
    // O que já está escrito: o texto só muda quando o número muda.
    int64 PontosEscritos = -1;
    int32 VidasEscritas = -1;
    int32 ComboEscrito = 0;
    // Antes do relógio da fase: em zero, o painel abria mostrando um combo que nunca houve.
    double ComboMudouEm = -1.0;
    double ComboAcabouEm = -1.0;
    bool bConvida = false;
    double ConferirConviteEm = 0.0;
};
