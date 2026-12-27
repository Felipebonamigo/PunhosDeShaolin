// PUNHOS DE SHAOLIN — armadilha do cenário: braseiro, estacas, sino, raízes, abismo, espetos, beirada, raio da torre,
// escadaria, troncos rolando, correntes, vitral e o círculo do ritual.
// A caixa (Area) cobre a armadilha; o que ela faz com quem chega voando ou andando é do núcleo
// (Nucleo/PDSArmadilha.h), com os números de Data/Armadilhas.csv (coluna Name = IdDaArmadilha).
// Montagem no mapa: arrastar um BP_Armadilha_<id>, escolher o IdDaArmadilha, ajustar a caixa e pôr a malha e os efeitos.
// Escadaria: a seta da armadilha (frente do ator) aponta escada abaixo. Troncos: a caixa é a encosta inteira, e o
// tronco rola do InicioDoTronco ao FimDoTronco (arrastar os dois no mapa).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSArmadilha.h"
#include "PDSArmadilhaDoCenario.generated.h"

class APDSDiretorDaFase;
class UBoxComponent;
class UNiagaraComponent;
class UPDSComponenteCombate;
class UNiagaraSystem;
class USoundBase;
class UStaticMesh;
class UStaticMeshComponent;

// Alguém caiu na armadilha e o golpe pegou (bMatou: inimigo comum morto na hora). Para o texto de estilo na tela.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoCairNaArmadilha, AActor*, Vitima, bool, bMatou);
// Quem jogou ganhou pontos de estilo.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoEstilo, AActor*, Quem, int32, Pontos);

// Quando o relógio dela anda (docs/caminho-vivo.md).
UENUM(BlueprintType)
enum class EPDSQuandoRola : uint8
{
    Sempre,
    NaCorrida,      // só no trecho da corrida
    NoChefeMenor,   // só com ele de pé: ele bate no chão e o tronco vem
};

UCLASS()
class PUNHOSDESHAOLIN_API APDSArmadilhaDoCenario : public AActor
{
    GENERATED_BODY()

public:
    APDSArmadilhaDoCenario();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Armadilha")
    TObjectPtr<UBoxComponent> Area;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Armadilha")
    TObjectPtr<UStaticMeshComponent> Malha;

    // Troncos: a malha do tronco, escondida até ele soltar.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Armadilha")
    TObjectPtr<UStaticMeshComponent> Tronco;

    // Linha de Data/Armadilhas.csv.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha")
    FName IdDaArmadilha = TEXT("braseiro");

    // Raio da torre: de 0 a 1, onde o ciclo começa (para os raios da fase não caírem juntos).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha", meta = (ClampMin = "0", ClampMax = "1"))
    float Desfase = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha")
    EPDSQuandoRola QuandoRola = EPDSQuandoRola::Sempre;

    // Começa sem fazer nada nem mostrar o efeito, até alguém chamar Acender (o fogo da tenda que ainda não caiu).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha")
    bool bApagada = false;

    UFUNCTION(BlueprintCallable, Category = "Armadilha")
    void Acender();

    // Abismo e beirada: o monge e o chefe que caem voltam por aqui (relativo à armadilha, em terra firme), com o dano
    // se chegaram voando; o inimigo comum que cai no vão morre. Zero: ninguém volta (só para armadilha sem vão).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha", meta = (MakeEditWidget = "true"))
    FVector PontoDeVolta = FVector::ZeroVector;

    // Finalização usando o cenário (Nucleo/PDSFinalizacao.h, coluna Lugar): onde a barriga de quem é jogado para,
    // relativo à armadilha.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Finalização", meta = (MakeEditWidget = "true"))
    FVector PontoDaFinalizacao = FVector::ZeroVector;

    // Quanto quem é jogado deita de costas no voo (graus).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Finalização", meta = (ClampMin = "0", ClampMax = "90"))
    float DeitaNaFinalizacao = 60.f;

    // O corpo fica preso nela pelo peito (estacas, espetos), em vez de cair ao lado.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Finalização")
    bool bSeguraOCorpo = false;

    // cm no plano deste ponto até a beira da caixa (0 dentro dela).
    float DistanciaDaBeira(const FVector& Onde) const;
    // A linha da tabela dela, ou nulo se não há (ou se já quebrou).
    const PDS::Regras::FArmadilha* GetDados() const { return bTemDados && !bQuebrada && !bApagada ? &Dados : nullptr; }
    // Morreu jogado nela por uma finalização: a faísca, o som, a badalada e o corpo no lugar. Sem golpe: já morreu.
    void ReceberFinalizado(AActor& Vitima);

    // Troncos: de onde o tronco sai e aonde chega (relativo à armadilha), e o raio de quem ele atropela.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Troncos", meta = (MakeEditWidget = "true"))
    FVector InicioDoTronco = FVector(-400.f, 0.f, 60.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Troncos", meta = (MakeEditWidget = "true"))
    FVector FimDoTronco = FVector(400.f, 0.f, 60.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Troncos", meta = (ClampMin = "10"))
    float RaioDoTronco = 90.f;

    // Troncos: metade do comprimento do tronco, atravessado no caminho (quem está nas pontas também é atropelado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Troncos", meta = (ClampMin = "10"))
    float LarguraDoTronco = 200.f;

    // Escadaria: o pulinho de cada degrau (cm/s para cima), para o corpo seguir rolando até o pé da escada.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Escadaria", meta = (ClampMin = "0"))
    float SubidaNaEscada = 250.f;

    // Legendas (Data/LegendasDeSom.csv) do relógio: quando o aviso acende e quando o golpe vem. None: sem legenda.
    // Raio: nada no aviso, "trovao" no golpe. Troncos: "tronco" no aviso. Ritual: "ritual" no aviso.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    FName LegendaDoAviso = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    FName LegendaDoGolpe = TEXT("trovao");

    // ── Efeitos ─────────────────────────────────────────────────────────────────────────
    // Sempre ligado (o fogo do braseiro, a névoa do abismo).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoParado = nullptr;

    // Em quem cai (faíscas, lascas de bambu, poeira). Sem sangue aqui: o sangue vai no EfeitoDeSangueDoToque.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoDoToque = nullptr;

    // O sangue em quem cai (as estacas, os espetos): só com o sangue ligado nas opções.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoDeSangueDoToque = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<USoundBase> SomDoToque = nullptr;

    // Raízes: a malha que sai do chão e se fecha no pé de quem ficou preso, e volta para a terra quando ele se solta.
    // O zero dela é o chão. Só imagem: quem prende é o combate.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UStaticMesh> MalhaNoPe = nullptr;

    // Sino: a onda que deixa tonto, e a badalada.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoDaBadalada = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<USoundBase> SomDaBadalada = nullptr;

    // Raio da torre: a marca no chão (acesa o tempo do Aviso) e o raio.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoDaMarca = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoDoRaio = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<USoundBase> SomDoRaio = nullptr;

    // Raio, troncos e ritual: o som do aviso (o ronco da encosta, o cântico do ritual).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<USoundBase> SomDoAviso = nullptr;

    // Vitral: os cacos e o vidro quebrando.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<UNiagaraSystem> EfeitoDaQuebra = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Armadilha|Efeitos")
    TObjectPtr<USoundBase> SomDaQuebra = nullptr;

    UPROPERTY(BlueprintAssignable, Category = "Armadilha")
    FPDSAoCairNaArmadilha AoCairNaArmadilha;

    UPROPERTY(BlueprintAssignable, Category = "Armadilha")
    FPDSAoEstilo AoEstilo;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    void LigarEfeitoParado();
    // O relógio pode andar agora? Fora da hora, volta ao começo do ciclo.
    bool HoraDeRolar();
    TWeakObjectPtr<APDSDiretorDaFase> Diretor;
    void Tocar(AActor* Ator);
    void TirarDoVao(AActor* Ator, UPDSComponenteCombate& Combate);
    bool PertoDaCamera(const FVector& Onde) const;
    void Badalar(const FVector& Centro);
    void CairORaio();
    void ApagarMarca();
    void AcenderAviso();
    void Quebrar();
    void SubirNoPe(const AActor& Ator, float Segundos);
    void AvancarNosPes(float DeltaSeconds);
    void Rolar(AActor* Ator, float Desce);
    void SoltarTronco();
    void AvancarTronco(float DeltaSeconds);
    FVector SentidoDoTronco() const;    // de Início a Fim, no plano e no mundo
    FVector EixoDoTronco() const;       // atravessado no caminho (o eixo do giro)
    void PararTronco();

    // Cópia da linha da tabela (membro simples, fora de TArray: tem std::string).
    PDS::Regras::FArmadilha Dados;
    bool bTemDados = false;
    PDS::Regras::FRelogioDoRaio Relogio;

    // Quando esta armadilha pegou cada lutador pela última vez (s do mundo), e pela última vez chegando voando.
    TMap<TWeakObjectPtr<AActor>, double> UltimoToque;
    TMap<TWeakObjectPtr<AActor>, double> UltimoVoo;

    // Vitral: depois de quebrado, a armadilha não faz mais nada.
    bool bQuebrada = false;

    // Troncos: rolando, há quanto tempo, e quem já foi atropelado nesta passada (um golpe por passada).
    bool bTroncoRolando = false;
    float DesdeQueSoltou = 0.f;
    TSet<TWeakObjectPtr<AActor>> AtropeladosNestaPassada;

    // Escadaria: degraus rolados por cada lutador na queda atual (zera quando ele para de rolar).
    TMap<TWeakObjectPtr<AActor>, int32> DegrausNaQueda;

    // As malhas que estão fora do chão agora: onde é o pé, há quanto tempo saíram e quanto ficam.
    struct FNoPe
    {
        TWeakObjectPtr<UStaticMeshComponent> Peca;
        FVector Chao = FVector::ZeroVector;
        float Ha = 0.f;
        float Fica = 0.f;
    };
    TArray<FNoPe> NosPes;

    // O efeito sempre ligado (apagado quando o vitral quebra).
    UPROPERTY()
    TObjectPtr<UNiagaraComponent> Parado = nullptr;

    UPROPERTY()
    TObjectPtr<UNiagaraComponent> Marca = nullptr;
};
