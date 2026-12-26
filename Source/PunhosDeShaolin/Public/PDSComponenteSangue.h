// PUNHOS DE SHAOLIN — o sangue e o desmembramento de um lutador.
//
// Vai em todo lutador (jogadores e inimigos), ao lado do UPDSComponenteCombate. A cada golpe recebido pergunta às
// regras (Nucleo/PDSSangue.h) quanto sangue sai e, se o golpe matou um inimigo, se arranca uma parte e qual. Faz o
// resto: jatos de Niagara no ponto do acerto, manchas e poça no chão, a roupa e a pele escurecendo de sangue, o
// osso escondido na malha, a parte voando com física e o toco jorrando. Jogador sangra mas não perde parte (ele
// renasce). Tudo respeita a opção "Sangue" do menu (padrão ligado).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/TimerHandle.h"
#include "PDSSangue.h"
#include "PDSTipos.h"
#include "PDSComponenteSangue.generated.h"

class UMaterialInterface;
class UNiagaraSystem;
class UPDSComponenteCombate;
class USkeletalMeshComponent;
class UStaticMesh;
class UNiagaraComponent;
class USceneComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoArrancar, EPDSParte, Parte, AActor*, ParteNoChao);

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteSangue : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteSangue();

    // ── Efeitos (Niagara) ───────────────────────────────────────────────────────────────
    // Jatos no ponto do acerto. Parâmetros de usuário lidos pelo sistema: Jatos (int), Intensidade (float),
    // Direcao (vetor, para onde o golpe empurra).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue")
    TObjectPtr<UNiagaraSystem> EfeitoDoJato;

    // Jorro preso no toco por alguns segundos depois de arrancar. Lê a Direcao (vetor, nos eixos do osso cortado): para onde o
    // membro seguia.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue")
    TObjectPtr<UNiagaraSystem> EfeitoDoToco;

    // Brasa e fumaça no corpo atingido por fogo (em vez de sangue).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue")
    TObjectPtr<UNiagaraSystem> EfeitoDaQueima;

    // ── Chão ────────────────────────────────────────────────────────────────────────────
    // De que é feito este corpo. Pedra (o Gigante) solta lascas e poeira pelo EfeitoDasLascas, mesmo com o sangue
    // desligado, e nunca perde parte; sombra (o Feiticeiro preso ao ritual) solta fumaça pelo EfeitoDaFumaca. O chefe
    // pega o seu da tabela Data/Chefes.csv.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sangue")
    EPDSCorpo TipoDeCorpo = EPDSCorpo::Carne;

    // Lascas de pedra e poeira, com os mesmos parâmetros do jato (Jatos, Intensidade, Direcao).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue")
    TObjectPtr<UNiagaraSystem> EfeitoDasLascas;

    // Fumaça escura, com os mesmos parâmetros do jato.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue")
    TObjectPtr<UNiagaraSystem> EfeitoDaFumaca;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Chão")
    TObjectPtr<UMaterialInterface> MaterialDoRespingo;

    // A poça embaixo do corpo (o material cresce sozinho com o tempo).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Chão")
    TObjectPtr<UMaterialInterface> MaterialDaPoca;

    // Metade da largura (cm) do respingo com intensidade 1 e da poça.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Chão")
    float TamanhoDoRespingo = 130.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Chão")
    float TamanhoDaPoca = 120.f;

    // ── Corpo ───────────────────────────────────────────────────────────────────────────
    // Parâmetro escalar dos materiais da roupa e da pele (0 limpo, 1 encharcado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    FName ParametroDeSangue = TEXT("Sangue");

    // Parâmetro escalar de queimado (0 a 1).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    FName ParametroDeQueimado = TEXT("Queimado");

    // Osso de cada parte (padrão do esqueleto da Epic, o mesmo do MetaHuman). O osso e tudo abaixo dele somem em
    // todas as malhas do lutador que o tenham (corpo, rosto, cabelo, roupa).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    TMap<EPDSParte, FName> Ossos;

    // A parte que voa: um Blueprint de APDSParteArrancada com a malha da parte, já com a tampa do corte.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    TMap<EPDSParte, TSubclassOf<AActor>> Partes;

    // Os pedaços de carne que voam dos golpes fortes e da morte (Blueprints de APDSParteArrancada), sorteados.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    TArray<TSubclassOf<AActor>> Pedacos;

    // Tampa do corte presa no toco (carne e osso), no osso pai do que foi arrancado, onde a parte começava. A malha dela
    // tem o zero na junta e os eixos do osso cortado, na pose de referência.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    TMap<EPDSParte, TObjectPtr<UStaticMesh>> Tampas;

    // Onde sai o jato do golpe comum: no osso do peito, que segue a pose (ajoelhado, deitado, pisado no chão). O
    // corte do roteiro sai no osso da parte cortada.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    FName OssoDoPeito = TEXT("spine_03");

    // Componentes com esta etiqueta (Component Tags) somem junto com a cabeça: o cabelo, a barba e os cílios do
    // MetaHuman (Groom, que não é malha com esqueleto e não some com o osso), um chapéu.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    FName EtiquetaDaCabeca = TEXT("Cabeca");

    // Segundos que a queima do fogo fica acesa no corpo depois do último golpe de fogo (um efeito só por lutador).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo", meta = (ClampMin = "0.1"))
    float TempoDaQueima = 3.f;

    // Segundos que o toco jorra.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo", meta = (ClampMin = "0"))
    float TempoDoJorro = 3.f;

    // Carne rasgando e osso quebrando, no lugar do corte.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sangue|Corpo")
    TObjectPtr<USoundBase> SomDoCorte;

    // Arrancou (para o que mais a cena quiser: a voz, a plateia). A câmera lenta da finalização já vem do roteiro, em C++: não pôr
    // outra aqui. Com o sangue desligado ou no corpo de pedra, não há corte e este evento não sai.
    UPROPERTY(BlueprintAssignable, Category = "Sangue")
    FPDSAoArrancar AoArrancar;

    // Arranca na hora (ensaio e cenas). Falso se a parte já foi ou o sangue está desligado.
    UFUNCTION(BlueprintCallable, Category = "Sangue")
    bool Arrancar(EPDSParte Parte, FVector Direcao, float Impulso = 900.f, float Subida = 450.f);

    UFUNCTION(BlueprintPure, Category = "Sangue")
    bool SangueLigado() const;

    // O roteiro da finalização arranca esta parte agora (impulso das regras; a cabeça voa mais alto).
    bool ArrancarNoRoteiro(PDS::Regras::EParte Parte, const FVector& Direcao);

    // O sangue foi desligado no menu, ou o monge renasceu: o corpo volta limpo e inteiro (sem sujeira, queima, tampa
    // nem jorro; as partes escondidas voltam a aparecer).
    void LimparDoCorpo();

    // Pinta o chão embaixo de um ponto. A mancha aponta para a Direcao (o respingo estica para lá; zero: para qualquer lado),
    // cresce em Cresce segundos e some sozinha, sem piscar.
    static void PintarChao(AActor& Quem, UMaterialInterface& Material, const FVector& De, float Tamanho, const FVector& Direcao, float Cresce);

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    // Osso: onde sai o jato (o da parte cortada); sem ele, o do peito.
    void Sangrar(const PDS::Regras::FSangue& Sangue, const FVector& Direcao, FName Osso = NAME_None);
    FVector PontoDoJato(const FVector& Direcao, FName Osso) const;
    // O sangue do jato cai adiante, no sentido do golpe, um instante depois.
    void Respingar(const FVector& Ponto, const FVector& Direcao, float Intensidade);
    // A poça nasce embaixo do corpo. Esperas: quantas vezes ela ainda espera ele parar de voar.
    void FazerPoca(float Atraso, int32 Esperas);
    void SoltarPedacos(int32 Quantos, const FVector& Ponto, const FVector& Direcao);
    void Queimar();
    // A queima apagou: a brasa do corpo vivo esfria aos poucos; o morto fica como caiu.
    void Esfriar();
    void SujarCorpo(FName Parametro, float Valor) const;
    bool FazerCorte(const PDS::Regras::FCorte& Corte, const FVector& Direcao);
    USkeletalMeshComponent* GetCorpo() const;

    UPROPERTY()
    TObjectPtr<UPDSComponenteCombate> Combate;

    PDS::Regras::FCorpo Corpo;
    float Sujeira = 0.f;
    float Queimado = 0.f;
    TWeakObjectPtr<UNiagaraComponent> Queima;
    FTimerHandle RelogioDaQueima;
    FTimerHandle RelogioDaPoca;
    // As tampas e os jorros presos nos tocos (somem no LimparDoCorpo).
    TArray<TWeakObjectPtr<USceneComponent>> NoToco;
    // O que estava preso no osso cortado (o capuz na cabeça): sumiu do corpo e foi com a parte. Volta no LimparDoCorpo.
    TArray<TWeakObjectPtr<USceneComponent>> PecasEscondidas;
};
