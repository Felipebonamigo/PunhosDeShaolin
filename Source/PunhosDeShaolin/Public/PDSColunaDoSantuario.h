// PUNHOS DE SHAOLIN — a coluna de um jogador no santuário: as habilidades de cada santuário já aberto (duas lado a lado, uma
// só vale) e as melhorias do monge dele, com o nível em contas de rosário. O cursor é de cada um e não passa pelo foco da
// interface: quem o move é o aperto do monge, que chega pelo diretor. As regras são as do Nucleo/PDSSantuario.h.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSSantuario.h"
#include "PDSColunaDoSantuario.generated.h"

class APDSDiretorDaFase;
class UImage;
class UPDSInstanciaDoJogo;
class UTextBlock;
class UVerticalBox;

// Uma linha da coluna: ou um par de habilidades, ou uma melhoria. O desenho é do WBP_LinhaDoSantuario.
UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSLinhaDoSantuario : public UUserWidget
{
    GENERATED_BODY()

public:
    // ── O par de habilidades ──
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Par;

    // A tinta atrás de cada uma, na cor do lado: cheia na escolhida, rala na outra.
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UImage> Tinta1;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UImage> Tinta2;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome1;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome2;

    // O traço embaixo da que está sob o cursor.
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Traco1;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Traco2;

    // ── A melhoria ──
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Melhoria;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Custo;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Traco;

    // Uma conta do rosário por nível: acesa, comprada.
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UImage> Conta1;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UImage> Conta2;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UImage> Conta3;

    // Lado: 0 ou 1 com o cursor nela; -1 sem.
    void MostrarHabilidades(const UPDSInstanciaDoJogo& Jogo, int32 Jogador, int32 Santuario, int32 Lado);
    void MostrarMelhoria(const UPDSInstanciaDoJogo& Jogo, FName Monge, FName Id, bool bComCursor);
};

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSColunaDoSantuario : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UImage> Marca;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UVerticalBox> Linhas;

    // O que faz o que está sob o cursor; no aviso de "Seguir" sem escolher, o aviso.
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Descricao;

    // "[botão] Seguir", ou "PRONTO" com o botão de voltar.
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Seguir;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Santuário")
    TSubclassOf<UPDSLinhaDoSantuario> ClasseDaLinha;

    void Abrir(int32 NovoJogador, const APDSDiretorDaFase& Diretor);
    // Verdadeiro se o cursor andou.
    bool Andar(FVector2D Direcao);

    enum class EConfirmou : uint8 { Nada, Escolheu, Comprou };
    EConfirmou Confirmar();

    void Avisar();
    // Refaz os textos: a compra de um muda o que o outro ainda pode comprar.
    void Atualizar(const APDSDiretorDaFase& Diretor);

private:
    FName Monge() const;

    int32 Jogador = 0;
    PDS::Regras::FCursorDoSantuario Onde;
    // Os santuários com habilidade para este monge, do primeiro ao de agora.
    TArray<int32> Santuarios;
    TArray<FName> Melhorias;
    bool bAvisando = false;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UPDSLinhaDoSantuario>> Feitas;
};
