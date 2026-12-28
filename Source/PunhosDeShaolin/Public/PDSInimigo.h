// PUNHOS DE SHAOLIN — o inimigo que luta de volta. O corpo e o golpe são do UPDSComponenteCombate (o mesmo do
// jogador); quem decide é o cérebro do núcleo (Nucleo/PDSIa.h), com os números de Data/Lutadores.csv.
//
// Este ator só traduz: conta ao cérebro o que vê (distância, golpe do alvo começando, ficha livre) e faz o que ele
// manda: andar até o lado do alvo, recuar, encarar, defender ou começar o golpe sorteado.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDSChefe.h"
#include "PDSElites.h"
#include "PDSGolpeFinal.h"
#include "PDSIa.h"
#include "PDSTipos.h"
#include "PDSInimigo.generated.h"

class UPDSComponenteCombate;
class UPDSComponenteSangue;
class UPDSComponenteSom;
class UPDSComponenteCorpo;
class UMotionWarpingComponent;
class UPhysicalAnimationComponent;
class UPDSSubsistemaLuta;
class APDSInimigo;
class UAnimMontage;
class UDamageType;
class UMaterialInterface;
class UNiagaraComponent;
class UNiagaraSystem;
class USoundBase;
class UStaticMesh;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoTeleportar, FVector, De, FVector, Para);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoInvocar, const TArray<APDSInimigo*>&, Invocados);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoMudarEtapa, EPDSEtapaDoChefe, Etapa);
// A cena final do chefe (Data/GolpesFinais.csv): começou ou acabou, o botão que acende (Monge nulo: qualquer um), o
// passo acertado ou falhado, e o monge que vacilou.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoCenaFinal, bool, bComecou, bool, bPerfeita, int32, Pontos);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoBotaoDaCena, int32, Passo, EPDSBotaoDoFim, Botao, AActor*, Monge);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoPassoDaCena, int32, Passo, bool, bAcertou, AActor*, Monge);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoVacilarNaCena, int32, Passo, AActor*, Monge);

UCLASS()
class PUNHOSDESHAOLIN_API APDSInimigo : public ACharacter
{
    GENERATED_BODY()

public:
    APDSInimigo();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteCombate> Combate;

    // Sangue e desmembramento (efeitos e partes ligados no Blueprint).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteSangue> Sangue;

    // O som do golpe em camadas (listas de sons ligadas no Blueprint).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteSom> Som;

    // A camada do corpo: o golpe anda até o alvo, o corpo cede com física, o morto cai solto (desliga com pds.Corpo 0).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UPDSComponenteCorpo> Corpo;

    // O passo do golpe até o alvo: a montagem marca a janela "Alvo" (Motion Warping) e o Corpo põe o destino.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UMotionWarpingComponent> AjusteDoGolpe;

    // As molas que deixam o corpo ceder ao golpe sem largar a animação.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Corpo")
    TObjectPtr<UPhysicalAnimationComponent> AnimacaoFisica;

    // Linha de Data/Lutadores.csv (e coluna Lutador de Data/Golpes.csv): sombra, garra, bruto, arqueiro...
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo")
    FName IdDoLutador = TEXT("sombra");

    // Vezes a vida da tabela (o diretor põe antes do BeginPlay: o chefe cresce com o número de monges).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo", meta = (ClampMin = "0.1"))
    float MultiplicadorDeVida = 1.f;

    // Vezes o dano e os pontos (o diretor põe antes do BeginPlay: o desafio do dia).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo", meta = (ClampMin = "0.1"))
    float MultiplicadorDeDanoExtra = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo", meta = (ClampMin = "0.1"))
    float MultiplicadorDePontos = 1.f;

    // Usa a vida, a armadura e a velocidade da tabela (desligar para ajustar à mão no Blueprint).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo")
    bool bUsarTabela = true;

    // Multiplica a velocidade da tabela (a conversão do 2D pode sair rápida demais no 3D).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo", meta = (ClampMin = "0.1", ClampMax = "2"))
    float EscalaDaVelocidade = 1.f;

    // Emenda a sequência da tabela (coluna Proximo) quando o golpe acerta, com a mesma regra do jogador. O protótipo
    // não fazia isso: a sequência do Mestre Sombra e do Grão-Presa nunca saía.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo")
    bool bEmendaSequencia = true;

    // Onde ele estava no eixo da fase no quadro anterior (cm). Quem escreve e usa é o diretor, na parede da arena.
    TOptional<float> EixoAnterior;

    // ── O caminho vivo (docs/caminho-vivo.md) ────────────────────────────────────────────
    // Repetida enquanto ele come, conversa ou vigia (o lobo que morde a carcaça). Sem ela, só fica ali.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Caminho vivo")
    TObjectPtr<UAnimMontage> MontagemDoQueFaz;

    // A luta de que ele faz parte (índice na fase). Quem escreve é o diretor; -1, nenhuma.
    int32 OndaDele = -1;
    // O atirador da passagem não sai do lugar até alguém chegar perto.
    bool bNoPosto = false;
    // Com nome, é um chefe menor: tem barra e anúncio, mas apanha, fica tonto e se finaliza como os comuns.
    FText NomeDeChefeMenor;

    // Já estava ali, sem saber do grupo. Centro: o que ele olha (o fogo, a carcaça).
    void Ocupar(FName Fazendo, const FVector& Centro);
    // Viu o grupo (ou o vizinho avisou): larga o que fazia, reagindo depois da demora.
    void Notar(float Demora);
    // Corre para avisar os outros: só anda até o ponto (o diretor o empurra para a frente a cada quadro) e não luta.
    void FugirPara(const FVector& Ponto);
    void PararDeFugir() { bFugindo = false; }

    UFUNCTION(BlueprintPure, Category = "Inimigo|Caminho vivo")
    bool EstaFugindo() const { return bFugindo; }

    bool AtiraDeLonge() const { return Perfil.DistanciaMax > 0; }

    UFUNCTION(BlueprintPure, Category = "Inimigo|Caminho vivo")
    bool EstaDistraido() const { return bDistraido; }

    UFUNCTION(BlueprintPure, Category = "Inimigo|Caminho vivo")
    bool EhChefeMenor() const { return !NomeDeChefeMenor.IsEmpty(); }

    // Para ensaiar: o inimigo não pensa (fica parado como o boneco de treino).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inimigo")
    bool bIaLigada = true;

    // O eixo "esquerda e direita da tela" no mundo, só quando não há câmera de jogador (mapa de ensaio). Com câmera,
    // o cerco e os invocados usam a direita da câmera que se vê (Nucleo/PDSCerco.h).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo")
    FVector EixoDoCerco = FVector(1.f, 0.f, 0.f);

    // Perto o bastante do ponto de chegada para parar de andar (cm).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo", meta = (ClampMin = "1"))
    float ToleranciaDeChegada = 20.f;

    // Graus por segundo ao virar para o alvo parado.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo", meta = (ClampMin = "1"))
    float VelocidadeDeGiro = 540.f;

    // Quem anda em quatro patas não anda de lado: rodeando o monge, o corpo vai no rumo do passo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido")
    bool bAndaDeFrente = false;

    // Do andar: a que passo se ajeita na vaga do cerco. No lobo é o do trote (300 cm/s), para a pata não patinar.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido")
    float RitmoRodeando = 0.5f;

    // Pelo que balança (Tools/montar-pc15.py, M_LoboPele): o material lê o vento da corrida num dado do corpo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido")
    bool bPeloAoVento = false;

    // Quanto do vento da corrida bate no pelo agora: 0 parado, 1 a 650 cm/s. Só enfeite: nada da luta sai daqui.
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Inimigo|Corpo comprido")
    float Vento = 0.f;

    // Até onde o corpo vai além da cápsula, contado do meio dela, sem a grossura (cm). Com CorpoAdiante em zero, vale só a
    // cápsula; com mais, quem está livre sai de cima dos outros corpos (Nucleo/PDSCerco.h, EmpurraoEntreCorpos).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido", meta = (ClampMin = "0"))
    float CorpoAdiante = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido", meta = (ClampMin = "0"))
    float CorpoAtras = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido", meta = (ClampMin = "1"))
    float RaioDoCorpo = 26.f;

    // O mais depressa que ele desliza para sair de cima de outro corpo (cm/s).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inimigo|Corpo comprido", meta = (ClampMin = "0"))
    float VelocidadeAoSair = 240.f;

    // Escreve a decisão sobre a cabeça.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inimigo")
    bool bMostrarDecisao = false;

    UFUNCTION(BlueprintPure, Category = "Inimigo")
    AActor* GetAlvo() const { return Alvo.Get(); }

    // Um monge provocou (UPDSComponenteCombate::Provocar): larga o alvo de agora e vai nele. Como qualquer alvo,
    // só troca de novo quando ele sair da luta (ou outro monge provocar).
    void SerProvocado(AActor* Provocador);

    // ── Elite (Data/Elites.csv; regras em Nucleo/PDSElites.h) ────────────────────────────
    // O diretor marca antes do BeginPlay. O Blueprint, no BeginPlay dele, acende o brilho na cor da elite (contorno
    // e olhos) e põe o nome dela na barra de vida.
    void DefinirElite(const PDS::Regras::FElite& Qual);

    UFUNCTION(BlueprintPure, Category = "Inimigo|Elite")
    bool EhElite() const { return bElite; }

    UFUNCTION(BlueprintPure, Category = "Inimigo|Elite")
    FName GetIdDaElite() const;

    UFUNCTION(BlueprintPure, Category = "Inimigo|Elite")
    FText GetNomeDaElite() const;

    UFUNCTION(BlueprintPure, Category = "Inimigo|Elite")
    FLinearColor GetCorDaElite() const;

    // ── Chefe ────────────────────────────────────────────────────────────────────────────
    // Nome para a barra de vida e o anúncio (coluna Nome da tabela).
    UFUNCTION(BlueprintPure, Category = "Chefe")
    FText GetNomeNaTela() const { return NomeNaTela; }

    // Quem o Feiticeiro chama (BP_Sombra). Sem classe, nasce o APDSInimigo puro (sem malha).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TSubclassOf<APDSInimigo> ClasseDosInvocados;

    // A fumaça e o som de quem some: nos dois pontos do teleporte (onde estava e onde apareceu) e na fuga.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<UNiagaraSystem> EfeitoDeSumir;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<USoundBase> SomDeSumir;

    // O gesto de cada etapa da luta (o grito, armar a bomba da fuga, ajoelhar). Etapa fora da lista não toca nada.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TMap<EPDSEtapaDoChefe, TObjectPtr<UAnimMontage>> MontagensDasEtapas;

    // Segundos entre o começo do grito e o empurrão: a hora em que o gesto se abre na montagem.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe", meta = (ClampMin = "0"))
    float EstouroDoGrito = 0.f;

    // A esfera que se vê com a proteção de pé (um material sobre a esfera da Unreal). O material recebe "Ergueu" e
    // "Batida": a hora do mundo em que ela subiu e a do último golpe que bateu nela.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<UStaticMesh> MalhaDaProtecao;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<UMaterialInterface> MaterialDaProtecao;

    // O raio dela, em cm, antes da escala do corpo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe", meta = (ClampMin = "1"))
    float RaioDaProtecao = 135.f;

    // O som do golpe que ela segura.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<USoundBase> SomDaProtecao;

    // Enquanto o corpo é de sombra (coluna Corpo de Data/Chefes.csv): o material que toma o traje inteiro e a fumaça
    // que sai dele. Quando ele ganha corpo, os dois saem.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<UMaterialInterface> MaterialDaSombra;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe")
    TObjectPtr<UNiagaraSystem> EfeitoDaSombra;

    UFUNCTION(BlueprintPure, Category = "Chefe")
    bool EstaVestidoDeSombra() const { return bDeSombra; }

    UFUNCTION(BlueprintPure, Category = "Chefe")
    UStaticMeshComponent* GetEsferaDaProtecao() const { return EsferaDaProtecao; }

    // Para o que mais escutar o teleporte: onde estava e onde apareceu.
    UPROPERTY(BlueprintAssignable, Category = "Chefe")
    FPDSAoTeleportar AoTeleportar;

    UPROPERTY(BlueprintAssignable, Category = "Chefe")
    FPDSAoInvocar AoInvocar;

    // A luta do chefe por etapas (Data/Chefes.csv): grito e fúria aos 50%, fuga, rendição, transformação, proteção.
    // A animação, o som, a câmera e a interface escutam isto.
    UPROPERTY(BlueprintAssignable, Category = "Chefe")
    FPDSAoMudarEtapa AoMudarEtapa;

    UFUNCTION(BlueprintPure, Category = "Chefe")
    EPDSEtapaDoChefe GetEtapaDoChefe() const;

    UFUNCTION(BlueprintPure, Category = "Chefe")
    bool TemEtapas() const { return bTemEtapas; }

    // Na fúria, ou com a proteção erguida (o clímax do Feiticeiro): a trilha toca a camada da fúria.
    bool EstaNaFuriaDoChefe() const { return bTemEtapas && PDS::Regras::ChefeNaFuria(EstadoDoChefe); }

    // O Golpe Conjunto acertou: com a proteção erguida, o chefe cai de vez (devolve true).
    bool ConjuntoAcertou(AActor* Origem);

    // Um monge entrou com a luta andando: a vida máxima cresce na razão, com a mesma fração de vida, e o piso da etapa
    // acompanha (o diretor chama, CrescerChefesComOGrupo).
    void CrescerComOGrupo(float Razao);

    // ── Cena final (Nucleo/PDSGolpeFinal.h) ──────────────────────────────────────────────
    // Montagem do chefe na cena: seções "Acerto1", "Falha1", "Acerto2"... (uma de cada por passo). Sem ela, a cena
    // roda só com os botões e os eventos.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chefe|Cena final")
    TObjectPtr<UAnimMontage> MontagemDaCenaFinal;

    // A câmera, a interface (WBP_BotaoDaCena sobre o monge) e as animações dos monges escutam estes.
    UPROPERTY(BlueprintAssignable, Category = "Chefe|Cena final")
    FPDSAoCenaFinal AoCenaFinal;

    UPROPERTY(BlueprintAssignable, Category = "Chefe|Cena final")
    FPDSAoBotaoDaCena AoBotaoDaCena;

    UPROPERTY(BlueprintAssignable, Category = "Chefe|Cena final")
    FPDSAoPassoDaCena AoPassoDaCena;

    UPROPERTY(BlueprintAssignable, Category = "Chefe|Cena final")
    FPDSAoVacilarNaCena AoVacilarNaCena;

    UFUNCTION(BlueprintPure, Category = "Chefe|Cena final")
    bool EstaNaCenaFinal() const { return bNaCenaFinal; }

    UFUNCTION(BlueprintPure, Category = "Chefe|Cena final")
    FText GetNomeDaCenaFinal() const;

    // A Grão-Presa tonta foi agarrada para a finalização: no lugar da do monge, entra a cena dela (devolve true).
    bool FinalizarComCena(AActor* Quem);

    // Um monge apertou um botão com a cena rodando (o subsistema da luta repassa). Devolve true se a cena o conhece.
    bool ReceberApertoNaCena(AActor* Monge, EPDSBotaoDoFim Botao);

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;
    // Caiu abaixo do fundo do mundo (um buraco sem a armadilha do vão): o comum morre ali, como de qualquer morte.
    virtual void FellOutOfWorld(const UDamageType& TipoDoDano) override;
    virtual void Tick(float DeltaSeconds) override;

private:
    void ViverDistraido(float DeltaSeconds);
    bool bDistraido = false;
    FName OQueFaz;
    FVector CentroDoQueFaz = FVector::ZeroVector;
    FVector LugarDoQueFaz = FVector::ZeroVector;
    float TempoFazendo = 0.f;
    float SentidoDaRonda = 1.f;
    bool bFugindo = false;
    FVector PontoDaFuga = FVector::ZeroVector;
    float SustoQueFalta = 0.f;

    UFUNCTION()
    void QuandoMorrer(AActor* Origem);

    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    bool UsarPoderDeChefe(AActor* OAlvo);
    void AvancarEtapas(float DeltaSeconds);
    void Gritar();
    void EmpurrarComOGrito();
    void TerminarComoVencido(bool bSumir);
    // A etapa virou: toca o gesto dela e avisa quem escuta.
    void AvisarEtapa();
    void SoltarFumaca(const FVector& Onde, float Tom) const;
    // A queda do chefe (anúncio, barra, câmera lenta do diretor), uma vez só: no golpe que o venceu.
    void AvisarQueOChefeCaiu();

    // O que acontece quando a cena final termina.
    enum class EDepoisDaCena : uint8 { Seguir, Render, Morrer };
    bool AbrirCenaFinal(EDepoisDaCena Depois, AActor* Origem);
    void RodarCenaFinal(float DeltaSeconds);
    void FecharCenaFinal();
    void TratarEventoDaCena(const PDS::Regras::FEventoDaCena& Evento);
    void TocarSecaoDaCena(const TCHAR* Prefixo, int32 Passo);
    void MatarDeVez(AActor* Origem);
    void AplicarEtapa();
    void MostrarProtecao(bool bErguida);
    void VestirDeSombra(bool bSombra);
    // Atrás do alvo, ou dos lados; só onde há chão e nenhuma parede no meio. Sem lugar, desiste desta vez.
    bool Teleportar(AActor* OAlvo, float Distancia);
    void Invocar();

    void AplicarTabela();
    AActor* ProcurarAlvo() const;
    // O que o inimigo vê neste quadro. Cada golpe novo do alvo é avisado uma vez só (a defesa sorteia por golpe).
    PDS::Regras::FVisaoIa Olhar(const AActor* OAlvo, const UPDSComponenteCombate* CombateDoAlvo, float DeltaSeconds);
    // A direita da tela no chão (o giro do trilho da câmera do grupo; sem diretor, a câmera do primeiro jogador; sem
    // ela, o EixoDoCerco).
    FVector DireitaDaTela() const;
    // Para onde andar em volta do alvo: a vaga do cerco de 360° dada a este inimigo entre os corpo a corpo que miram
    // o mesmo alvo (o atirador fica no lado da tela em que está), ou o passo do contorno até ela.
    FVector PontoNoCerco(const AActor* OAlvo, float Distancia) const;
    // A vaga dá para ficar: sem parede entre o alvo e ela, com chão embaixo, fora da área de uma armadilha e longe de
    // outro monge vivo.
    bool VagaServe(const AActor* OAlvo, const FVector& Ponto) const;
    void Obedecer(const PDS::Regras::FDecisaoIa& Decisao, const AActor* OAlvo, float DeltaSeconds);
    // Ritmo: a fração do andar (o ajeitar na vaga é devagar).
    void AndarAte(const FVector& Destino, float Ritmo = 1.f);
    void SoprarOPelo(float DeltaSeconds);
    void SairDeCima(float DeltaSeconds);
    void Encarar(const AActor* OAlvo, float DeltaSeconds, bool bNaHora);
    void DevolverFichaSeAcabou();
    UPDSSubsistemaLuta* GetLuta() const;
    int32 IdDaFicha() const { return static_cast<int32>(GetUniqueID()); }

    PDS::Regras::FPerfilIa Perfil;
    PDS::Regras::FCerebroIa Cerebro;
    // Neste tique ele se ajeita na vaga do cerco (anda de lado, de frente para o alvo).
    bool bRodeando = false;
    PDS::Regras::FMemoriaDoChefe MemoriaDoChefe;
    // A linha do chefe em Data/Chefes.csv (cópia: tem std::string, fora de contêiner da Unreal) e a etapa atual.
    PDS::Regras::FChefe LutaDoChefe;
    PDS::Regras::FEstadoDoChefe EstadoDoChefe;
    bool bTemEtapas = false;
    bool bChefeJaCaiu = false;
    // A fuga ou a rendição começou com a cena final: o aviso da etapa (a fumaça, o ajoelhar) espera a cena acabar.
    bool bEtapaEsperaACena = false;
    // Com a proteção de pé, o tempo até encher de novo o chi dos monges (RecargaNaProtecao).
    float TempoParaEncherChi = 0.f;
    // A cena final rodando (a cópia tem std::string: membro simples, fora de contêiner da Unreal).
    PDS::Regras::FCenaFinal Cena;
    bool bNaCenaFinal = false;
    EDepoisDaCena DepoisDaCena = EDepoisDaCena::Seguir;
    TWeakObjectPtr<AActor> OrigemDaCena;
    TArray<TWeakObjectPtr<UPDSComponenteCombate>> MongesNaCena;
    UPROPERTY(Transient)
    TObjectPtr<UStaticMeshComponent> EsferaDaProtecao;

    UPROPERTY(Transient)
    TObjectPtr<UNiagaraComponent> FumacaDaSombra;

    // O traje de antes da sombra, encaixe por encaixe.
    UPROPERTY(Transient)
    TArray<TObjectPtr<UMaterialInterface>> TrajeDeCarne;

    bool bDeSombra = false;
    float VelocidadeDaTabela = 0.f;
    TWeakObjectPtr<AActor> UltimoAgressor;
    FText NomeNaTela;
    TWeakObjectPtr<AActor> Alvo;
    // O golpe do alvo que o inimigo já viu: de quem é e há quanto tempo estava (um golpe novo zera o tempo).
    TWeakObjectPtr<UPDSComponenteCombate> GolpeVistoDe;
    float TempoDoGolpeVisto = 0.f;
    // A elite (cópia: tem std::string, membro simples fora de contêiner da Unreal).
    PDS::Regras::FElite Elite;
    bool bElite = false;
};
