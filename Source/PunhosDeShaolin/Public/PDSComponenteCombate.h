// PUNHOS DE SHAOLIN — componente de combate: a ponte entre o ator da Unreal e as regras puras (Nucleo/PDSRegras.h).
//
// Quem decide dano, reação, combo, chi, defesa e sequência é o núcleo, testado na nuvem. Este componente só:
// lê Data/Golpes.csv, toca a montagem de cada golpe no ritmo da tabela, procura quem está na área do golpe durante
// a fase ativa, aplica o resultado no corpo (empurrão, lançamento, gravidade) e dá o peso (congelamento e tremor).
//
// A tabela manda no tempo: a montagem toca com a velocidade que faz a duração dela caber no "Total" do golpe.
// A área de acerto, por ora, é uma caixa na frente do lutador com o "Alcance" e a "Altura" da tabela, como no
// protótipo. O acerto pelo osso da mão ou do pé vem depois, quando as animações definitivas chegarem.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/TimerHandle.h"
#include "Templates/SubclassOf.h"
#include "PDSAcessibilidade.h"
#include "PDSArmadilha.h"
#include "PDSArmas.h"
#include "PDSBrasa.h"
#include "PDSCaminho.h"
#include "PDSChefe.h"
#include "PDSCorrida.h"
#include "PDSDupla.h"
#include "PDSAparar.h"
#include "PDSPisao.h"
#include "PDSPostura.h"
#include "PDSQuique.h"
#include "PDSReacao.h"
#include "PDSEsquiva.h"
#include "PDSEstilo.h"
#include "PDSFase.h"
#include "PDSFinalizacao.h"
#include "PDSListaDeGolpes.h"
#include "PDSPoderes.h"
#include "PDSProvocacao.h"
#include "PDSRegras.h"
#include "PDSResultado.h"
#include "PDSTipos.h"
#include "PDSComponenteCombate.generated.h"

class ACharacter;
class APDSArmaNoChao;
class APDSArmadilhaDoCenario;
class APDSProjetil;
class UAnimMontage;
class UCameraShakeBase;
class UNiagaraSystem;
class USoundBase;
class UCharacterMovementComponent;

// A pose de um estado do combate (no ar, caído, levantando, tonto, em guarda): a montagem e como tocá-la.
USTRUCT(BlueprintType)
struct FPDSPose
{
    GENERATED_BODY()

    // Desligue o "Enable Auto Blend Out" nela para segurar o último quadro enquanto o estado durar.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pose")
    TObjectPtr<UAnimMontage> Montagem = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pose", meta = (ClampMin = "0.01"))
    float Ritmo = 1.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoAcertar, AActor*, Alvo, float, Dano, EPDSReacao, Reacao, FVector, Local);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoReceber, AActor*, Origem, float, Dano, EPDSReacao, Reacao, float, VidaRestante);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoIniciarGolpe, FName, Golpe, bool, Especial);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoMorrer, AActor*, Origem);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoAgarrar, AActor*, Preso);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoArremessar, AActor*, Preso);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoFinalizar, AActor*, Alvo, int32, Pontos);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoComecarFinalizacao, AActor*, Alvo, FName, Finalizacao, FText, Nome);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoTerminarFinalizacao);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoCameraLentaDaFinalizacao, bool, bLigada);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoGolpeDaFinalizacao, bool, bFinal);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoMudarFuria, bool, bNaFuria);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoEsquivar, bool, bPerfeita);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoAparar, AActor*, QuemBateu);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoQuebrarGuarda, AActor*, QuemQuebrou);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoQuicar, bool, bParede, FVector, Onde, FVector, Normal);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoMudarNota, EPDSNotaDeEstilo, Nota);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoMudarArma, FName, Arma, int32, Usos);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoQuebrarArma, FName, Arma);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoArremessarArma, FName, Arma);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoMudarCorrida, bool, bCorrendo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoGolpeEmDupla, AActor*, Alvo, int32, Corrente, bool, bLancou,
    int32, Parceiro);

// A reação do núcleo como o Blueprint enxerga.
EPDSReacao PDSParaReacao(PDS::Regras::EReacao Reacao);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoEspecialNegado);

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteCombate : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteCombate();

    // ── Ajustes (no Blueprint do lutador) ────────────────────────────────────────────────
    // Coluna "Lutador" de Data/Golpes.csv: long, shen, sombra, garra...
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    FName Lutador = TEXT("long");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    EPDSLado Lado = EPDSLado::Jogador;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate", meta = (ClampMin = "1"))
    float VidaMaxima = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    bool bArmadura = false;

    // Golpe leve não o faz cambalear nem parado (a elite Couraçada; o inimigo liga ao nascer).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    bool bFirme = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    bool bChefe = false;

    // Inimigo com pouca vida fica tonto ao levantar (chefe com 10%). Falso no chefe que foge, se rende ou ergue
    // proteção (Data/Chefes.csv): esses não são finalizados.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    bool bPodeFicarTonto = true;

    // Fica tonto toda vez que levanta, com qualquer vida (o boneco de treino do desafio que pede finalizar).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate")
    bool bSempreTontoAoLevantar = false;

    // A parte deste monge no Golpe Conjunto (Shen ergue a coluna de pedra, Long a incendeia).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemDoConjunto;

    // A coluna do Conjunto, à frente dos dois: ela, o pó e o som de quando rompe o chão; e o que se vê e se ouve quando
    // ela estoura, na hora do acerto.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TSubclassOf<AActor> ColunaDoConjunto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UNiagaraSystem> EfeitoDoConjunto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<USoundBase> SomDoConjunto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UNiagaraSystem> EstouroDoConjunto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<USoundBase> SomDoEstouro;

    // Sozinho contra a proteção, quem entra ao lado: o outro monge, só de cena (um ator com malha, sem controle e sem
    // combate, que toca a MontagemDoParceiro e some no fim).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TSubclassOf<AActor> ParceiroDeCena;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemDoParceiro;

    // Quanto vale derrotar este lutador (coluna Pontos de Data/Lutadores.csv; a finalização paga 500 + o dobro).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate", meta = (ClampMin = "0"))
    int32 Pontos = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    EPDSDificuldade Dificuldade = EPDSDificuldade::Normal;

    // O Caminho do Mestre (Nucleo/PDSCaminhoDoMestre.h): o monge apanha mais, por cima da dificuldade.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate")
    bool bCaminhoDoMestre = false;

    // Montagem de cada golpe, pela coluna "Golpe": soco1, soco2, soco3, chute, chuteAereo, investida, especial.
    // Golpe sem montagem funciona do mesmo jeito (o acerto sai na hora da tabela), só não se vê.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TMap<FName, TObjectPtr<UAnimMontage>> Montagens;

    // Em que fração (0 a 1) da montagem do golpe o punho está esticado: o ritmo muda ali para ele chegar quando o dano
    // entra (o "Inicio" da tabela). Golpe fora da lista toca num ritmo só.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TMap<FName, float> InstanteDoAcerto;

    // A pose de cada estado, tocada ao entrar nele e tirada ao sair. Estado fora da lista fica com o ABP. É o lugar das
    // poses do PC-03, em vez de um grafo de estados no ABP: vale para qualquer ABP que tenha o DefaultSlot.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TMap<EPDSEstado, FPDSPose> Poses;

    // Reações: montagens tocadas ao apanhar (sem montagem, só o corpo é empurrado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemAtingido = nullptr;

    // Mais de uma por tipo de tranco, tocadas em rodízio (Nucleo/PDSReacao.h). Lista vazia: toca a MontagemAtingido.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TArray<TObjectPtr<UAnimMontage>> TrancosLeves;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TArray<TObjectPtr<UAnimMontage>> TrancosFortes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TArray<TObjectPtr<UAnimMontage>> TrancosNasCostas;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemBloqueio = nullptr;

    // Enroscado nas correntes (vazio: toca a MontagemAtingido).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemEnroscado = nullptr;

    // Agarrão. A joelhada usa Montagens["joelhada"]; as outras tocam uma vez, sem a tabela mandar no tempo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Agarrão")
    TObjectPtr<UAnimMontage> MontagemAgarrar = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Agarrão")
    TObjectPtr<UAnimMontage> MontagemAgarrado = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Agarrão")
    TObjectPtr<UAnimMontage> MontagemArremessar = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Agarrão")
    TObjectPtr<UAnimMontage> MontagemArremessado = nullptr;

    // Finalização: as duas montagens são um par (quem finaliza e quem é finalizado), com a mesma duração.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Finalização")
    TObjectPtr<UAnimMontage> MontagemFinalizar = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Finalização")
    TObjectPtr<UAnimMontage> MontagemFinalizado = nullptr;

    // As finalizações de Data/Finalizacoes.csv. Em quem finaliza, pela coluna Id (coiceDoDragao → AM_Long_Coice...);
    // em quem é finalizado, o par, pela Chave (long.coiceDoDragao → AM_Sombra_Finalizado_Coice...). Sem montagem
    // vale a MontagemFinalizar/MontagemFinalizado de sempre (o roteiro roda igual: partes, morte e câmera lenta).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Finalização")
    TMap<FName, TObjectPtr<UAnimMontage>> MontagensDasFinalizacoes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Finalização")
    TMap<FName, TObjectPtr<UAnimMontage>> MontagensAoSerFinalizado;

    // Velocidade do mundo na câmera lenta da finalização.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Finalização", meta = (ClampMin = "0.05", ClampMax = "1"))
    float EscalaDaCameraLenta = 0.3f;

    // Projétil de cada tipo, pela coluna "Projetil" de Data/Golpes.csv (fogo, flecha, shuriken, caveira).
    // Tipo sem Blueprint usa o APDSProjetil puro: acerta e ilumina, mas sem efeito nem som.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Projétil")
    TMap<FName, TSubclassOf<APDSProjetil>> Projeteis;

    // De onde o projétil sai: o osso (se existir na malha) ou, sem osso, este deslocamento a partir do centro do
    // lutador (x para a frente, z para cima).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Projétil")
    FName OssoDoProjetil = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Projétil")
    FVector SaidaDoProjetil = FVector(70.f, 0.f, 20.f);

    // Efeito que nasce preso ao OssoDoProjetil quando o golpe começa (o brilho do chi nas mãos antes do Sopro). Chave =
    // coluna Golpe. O efeito acaba sozinho; o som toca junto.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Projétil")
    TMap<FName, TObjectPtr<UNiagaraSystem>> CargaDoGolpe;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Projétil")
    TMap<FName, TObjectPtr<USoundBase>> SomDaCarga;

    // Tremor de câmera no acerto forte; a força vem da coluna "Tremor" (mínimo 1).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Peso")
    TSubclassOf<UCameraShakeBase> TremorDeAcerto;

    // Tremor no acerto leve, como fração do forte. 0 desliga.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Peso", meta = (ClampMin = "0", ClampMax = "1"))
    float TremorLeve = 0.25f;

    // Velocidade do tempo do atacante e do alvo durante o congelamento de acerto ("Congela" da tabela).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Peso", meta = (ClampMin = "0.01", ClampMax = "1"))
    float TempoNoCongelamento = 0.05f;

    // Multiplicador da gravidade enquanto o lutador voa depois de um golpe. O protótipo usava gravidade de ~5 g:
    // é o que faz o lançamento subir rápido e cair rápido, e o malabarismo caber na tela.
    // Os inimigos e o boneco de treino usam 3 (no construtor deles).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Peso", meta = (ClampMin = "0.5"))
    float GravidadeNoAr = 5.f;

    // Largura da caixa de acerto (o "Alcance" é o comprimento e a "Altura" é a altura).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Acerto", meta = (ClampMin = "10"))
    float LarguraDoAcerto = 120.f;

    // O alcance dos golpes de frente cresce com o tamanho do lutador (a coluna Escala de Data/Lutadores.csv), como a distância
    // em que a IA ataca: sem isso, o soco do Bruto (1,38) e da Grão-Presa (1,5) não chegava ao monge. O inimigo põe.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate|Acerto")
    float EscalaDoAlcance = 1.f;

    // Teste: o especial não gasta chi (para ensaiar o poder sem encher o chi antes).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Teste")
    bool bChiInfinito = false;

    // Desenha a caixa de acerto durante a fase ativa (verde: errou, vermelha: acertou).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combate|Acerto")
    bool bMostrarAcerto = false;

    // ── Eventos (efeito, som, número de dano) ───────────────────────────────────────────
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoAcertar AoAcertar;

    // Especial apertado sem chi bastante (o protótipo tocava o som "negado"). Também: a Fúria sem o chi cheio e o
    // Bastão Eco com o outro ainda no ar.
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoEspecialNegado AoEspecialNegado;

    // O Bastão Eco deste monge está voando (o Blueprint esconde o bastão da mão enquanto isto for verdade).
    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EstaComOBastaoNoAr() const;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Som")
    TObjectPtr<USoundBase> SomDoNegado = nullptr;

    // Treme a câmera de quem controla este monge (respeita a opção de tremor). Força 1 = golpe forte.
    void TremerCamera(float Forca) const;

    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoReceber AoReceber;

    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoIniciarGolpe AoIniciarGolpe;

    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoMorrer AoMorrer;

    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoAgarrar AoAgarrar;

    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoArremessar AoArremessar;

    // Para a câmera da finalização, o texto e o som.
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoFinalizar AoFinalizar;

    // Qual finalização começou e o nome dela na tela ("GARRAS DO TIGRE").
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoComecarFinalizacao AoComecarFinalizacao;

    // A finalização acabou e quem finalizou voltou a lutar: a câmera volta ao grupo (PC-12).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoTerminarFinalizacao AoTerminarFinalizacao;

    // O instante mais forte da finalização começou (true) ou passou (false): silêncio curto, câmera (PC-12).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoCameraLentaDaFinalizacao AoCameraLentaDaFinalizacao;

    // Um golpe do roteiro da finalização pegou; bFinal é o que mata. O controle de quem finaliza vibra (PC-12).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoGolpeDaFinalizacao AoGolpeDaFinalizacao;

    // ── Comandos ─────────────────────────────────────────────────────────────────────────
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Soco();

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Chute();

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Especial();

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void DefinirDefesa(bool bDefender);

    // O botão de agarrar: finaliza o tonto, agarra quem dá para segurar, soca no vazio. Segurando, arremessa.
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Agarrar();

    // Para onde o jogador aponta o analógico (no mundo; zero = para a frente). O arremesso vai para lá. Defendendo,
    // um peteleco no analógico é esquiva (RB com direção).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void DefinirMira(FVector Direcao);
    // O analógico no chão (tamanho até 1), zero solto.
    FVector GetMira() const { return Mira; }

    // ── Provocação (Nucleo/PDSProvocacao.h) ──────────────────────────────────────────────
    // Chama os inimigos mais perto (os chefes não caem): eles largam quem caçavam e vêm neste monge. Parado por
    // DuracaoDaProvocacao; aguentando até o fim, e tendo puxado alguém, ganha chi. Falso fora da hora (ocupado, na
    // recarga, inimigo).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    bool Provocar();

    // Jogado longe sem passar pelo golpe (o grito do chefe): o gesto acaba ali, sem chi.
    void CortarProvocacao();

    // Segundos até poder provocar de novo (0 = pronto), para o ícone do HUD.
    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetRecargaDaProvocacao() const { return Provocacao.Recarga; }

    // A animação de chamar para a luta (um gesto de 1,2 s, sem sair do lugar).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Montagens")
    TObjectPtr<UAnimMontage> MontagemDaProvocacao = nullptr;

    // ── Esquiva e golpe direcional (Nucleo/PDSEsquiva.h) ─────────────────────────────────
    // O passo da esquiva na direção (no mundo). Falso se não deu (ocupado, no ar, na recarga).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    bool Esquivar(FVector Direcao);

    // O analógico direito: gira para a direção (mirando o inimigo no cone, se houver) e soca.
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void GolpeNaDirecao(FVector Direcao);

    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EstaNoContra() const { return PDS::Regras::EmContra(Esquiva); }

    // Quanto resta da janela do contra-ataque, de 1 a 0 (o brilho no corpo do monge).
    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetFracaoDoContra() const { return PDS::Regras::FracaoDoContra(Esquiva); }

    // ── Nota de estilo (Nucleo/PDSEstilo.h) ──────────────────────────────────────────────
    UFUNCTION(BlueprintPure, Category = "Combate|Estilo")
    EPDSNotaDeEstilo GetNotaDeEstilo() const;

    UFUNCTION(BlueprintPure, Category = "Combate|Estilo")
    FText GetNomeDaNotaDeEstilo() const;

    // Quanto da nota já encheu (0 a 1).
    UFUNCTION(BlueprintPure, Category = "Combate|Estilo")
    float GetFracaoDaNota() const { return PDS::Regras::FracaoDentroDaNota(Estilo); }

    // Uma ação bonita (só monge). As de golpe, arremesso, armadilha, finalização e esquiva já são contadas aqui.
    void RegistrarEstilo(PDS::Regras::EAcaoDeEstilo Acao);

    // Tira os pontos de estilo juntados, sem pagar (o continuar zera os pontos e o bônus junto).
    int32 ColherBonusDeEstilo();

    // Paga os pontos de estilo juntados: entram nos pontos e na ficha da fase (BonusDeEstilo). O diretor chama ao
    // concluir a fase e no fim de jogo (a Sobrevivência e a história que acabou também pagam o que juntaram).
    int32 PagarBonusDeEstilo();

    // Começa um golpe pelo id da coluna "Golpe". Falso se o lutador não pode agir ou o golpe não existe.
    UFUNCTION(BlueprintCallable, Category = "Combate")
    bool IniciarGolpe(FName Golpe);

    // Volta ao estado livre sem mexer na vida (o chefe que some no meio do combo volta pronto para agir).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Recompor();

    // Renasce na fase: vida cheia, chi de pelo menos 30, combo zerado, pontos mantidos e intocável por 2,5 s.
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Renascer();

    // O que o jogador trouxe da fase anterior (a instância do jogo guarda; o diretor da fase devolve).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void CarregarEstado(float NovaVida, int32 NovoChi, int64 NovosPontos);

    // Vezes o dano dos golpes deste lutador (o inimigo de elite; o monge usa o das melhorias).
    void DefinirMultiplicadorDeDano(float Multiplicador) { MultiplicadorDeDano = FMath::Max(0.1f, Multiplicador); }

    // Pontos por derrotar um inimigo (a finalização já paga a dela).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void GanharPontos(int32 Quantos);

    // Foi derrotado por finalização (para não pagar os pontos duas vezes).
    UFUNCTION(BlueprintPure, Category = "Combate")
    bool FoiFinalizado() const { return bFoiFinalizado; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EstaIntocavel() const { return Intocavel > 0.f; }

    // Intocável por estes segundos (quem entra no meio da fase); nunca encurta o que já tinha.
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void FicarIntocavel(float Segundos) { Intocavel = FMath::Max(Intocavel, Segundos); }

    // A cena final do chefe acabou: o golpe que fecha precisa passar.
    void PerderIntocavel() { Intocavel = 0.f; }

    // Entra na cena final do chefe: larga o golpe e quem segura, fica de pé (se não está preso nem finalizando), para e
    // fica intocável por estes segundos.
    void EntrarNaCena(float Segundos);

    // A cena final da Grão-Presa substitui a finalização: para os finais (Nucleo/PDSCaminho.h), conta como finalizada.
    void MarcarFinalizado() { bFoiFinalizado = true; }

    // Chá ou pergaminho (regras do núcleo).
    void PegarItem(PDS::Regras::EItem Item);

    // ── Armas do cenário (Nucleo/PDSArmas.h, Data/Armas.csv) ─────────────────────────────
    // Com arma na mão, o soco e o chute batem com ela (dano, alcance e natureza da arma) e cada golpe que acerta
    // gasta um uso; o agarrar arremessa. Quem cai larga a arma no chão, com os usos que sobraram.
    // Usos 0 = arma nova. Classe: de onde ela veio, para voltar ao chão igual.
    void PegarArma(const PDS::Regras::FArma& Arma, int32 Usos, TSubclassOf<APDSArmaNoChao> Classe);

    UFUNCTION(BlueprintPure, Category = "Combate|Arma")
    bool TemArma() const { return PDS::Regras::TemArma(ArmaNaMao); }

    UFUNCTION(BlueprintPure, Category = "Combate|Arma")
    FName GetArma() const;

    UFUNCTION(BlueprintPure, Category = "Combate|Arma")
    int32 GetUsosDaArma() const { return ArmaNaMao.Usos; }

    // O Blueprint põe a malha na mão (Arma = NAME_None: mão vazia) e mostra os usos.
    UPROPERTY(BlueprintAssignable, Category = "Combate|Arma")
    FPDSAoMudarArma AoMudarArma;

    // A arma acabou na mão (no último uso): lascas, cacos, som. A que se espatifa no arremesso não chama isto (os
    // cacos saem onde ela bate: o efeito de impacto do Blueprint do projétil dela, em Projeteis).
    UPROPERTY(BlueprintAssignable, Category = "Combate|Arma")
    FPDSAoQuebrarArma AoQuebrarArma;

    // A arma saiu da mão arremessada (antes do AoMudarArma vazio): a animação do arremesso.
    UPROPERTY(BlueprintAssignable, Category = "Combate|Arma")
    FPDSAoArremessarArma AoArremessarArma;

    // Até onde (cm) o agarrar alcança uma arma no chão.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Arma", meta = (ClampMin = "0"))
    float RaioDePegarArma = 130.f;

    // Volta à vida cheia e ao estado livre (boneco de treino, recomeço de fase).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void Restaurar();

    // ── Poderes e Fúria (Nucleo/PDSPoderes.h, Data/Poderes.csv) ────────────────────────────
    // Segurando LT: o próximo RT é a Fúria (com o chi cheio).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    void DefinirFuria(bool bSegurando) { bSegurandoFuria = bSegurando; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EstaNaFuria() const { return PDS::Regras::EstaNaFuria(Furia); }

    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetFuriaRestante() const { return Furia.Resta; }
    // De 1 a 0, já com a melhoria "Fúria mais longa": é o que a barra da Fúria mostra.
    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetFracaoDaFuria() const { return PDS::Regras::FracaoDaFuria(Furia); }

    // Liga e desliga a Fúria (brilho, som, aura, música).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoMudarFuria AoMudarFuria;

    // Esquivou (o rastro, o som do pano); bPerfeita: escapou de um golpe no meio (câmera lenta, brilho do contra).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoEsquivar AoEsquivar;

    // Aparou (Nucleo/PDSAparar.h): a faísca e o "tlim" do metal entre os dois, o brilho do contra. QuemBateu é quem
    // ficou desequilibrado, ou o projétil que sumiu.
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoAparar AoAparar;

    // A guarda quebrou (Nucleo/PDSPostura.h): o estalo, a faísca larga, a pose aberta. QuemQuebrou é quem bateu.
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoQuebrarGuarda AoQuebrarGuarda;

    // Quicou (Nucleo/PDSQuique.h): na parede (poeira, rachadura) ou no chão depois de cravado (poeira em anel). Onde é o
    // ponto da batida (na parede) ou o pé do lutador (no chão); Normal, para onde a superfície está virada (o decalque
    // da rachadura).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoQuicar AoQuicar;

    // A postura de 0 a 1, para a barra perto do lutador (só aparece acima de zero).
    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetFracaoDaPostura() const { return PDS::Regras::FracaoDaPostura(Postura); }

    // Em quem bateu: o golpe pegou o inimigo logo depois do golpe de outro monge (Nucleo/PDSDupla.h). Corrente é a
    // corrente depois do golpe (2, 3...); bLancou: a corrente completou e o inimigo foi para o alto (o brilho dos
    // dois punhos, o som do sino); falso no chefe, na armadura, no firme, no alvo que já estava no ar e no que
    // morreu. Parceiro: o jogador (0 a 3) do golpe anterior, para a faísca nas cores dos dois (GetCorDoJogador).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoGolpeEmDupla AoGolpeEmDupla;

    // ── Correr (Nucleo/PDSCorrida.h) ─────────────────────────────────────────────────────
    // O lutador passa o tamanho do analógico de andar (0 a 1) a cada quadro em que move, e 0 ao soltar. Só monges
    // correm: o componente cuida da velocidade deles (andar do Blueprint, corrida pela tabela, Fúria).
    void DefinirEmpurrao(float Forca) { ForcaDoEmpurrao = FMath::Clamp(Forca, 0.f, 1.f); }

    // Para o Blueprint de animação (o ciclo de correr) e a poeira nos pés.
    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EstaCorrendo() const { return Corrida.Correndo; }

    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoMudarCorrida AoMudarCorrida;

    // A corrente da dupla neste inimigo (0 a 3), para a interface mostrar os dois punhos acendendo.
    UFUNCTION(BlueprintPure, Category = "Combate")
    int32 GetCorrenteDaDupla() const { return Dupla.Corrente; }

    // A nota de estilo mudou (o nome ao lado da barra de vida acende ou apaga).
    UPROPERTY(BlueprintAssignable, Category = "Combate")
    FPDSAoMudarNota AoMudarNota;

    // O passo da esquiva para cada lado do monge (frente, trás, esquerda, direita).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemEsquivaFrente = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemEsquivaTras = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemEsquivaEsquerda = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combate|Animação")
    TObjectPtr<UAnimMontage> MontagemEsquivaDireita = nullptr;

    // Os poderes que valem nesta fase (coluna Golpe), na ordem parado, frente, trás, para a interface.
    UFUNCTION(BlueprintPure, Category = "Combate")
    TArray<FName> GetPoderesLiberados() const;

    // Tem o chi deste poder e, no Bastão Eco, o bastão na mão. É o que acende o desenho dele na tela.
    UFUNCTION(BlueprintPure, Category = "Combate")
    bool TemOQuePrecisa(FName Poder) const;

    // A lista de golpes da pausa para este monge: básicos, agarrão, poderes (com o cadeado dos trancados nesta
    // fase), finalizações e o que se faz junto (Nucleo/PDSListaDeGolpes.h). Lê Data/ListaDeGolpes.csv do disco:
    // chamar ao abrir a tela e guardar (por isso não é Pure).
    UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "Combate")
    TArray<FPDSGolpeDaLista> GetListaDeGolpes() const;

    // ── Chefes e Golpe Conjunto ──────────────────────────────────────────────────────────
    // Nenhum golpe leva a vida abaixo disto: o chefe que foge, se rende ou renasce, e a proteção do Feiticeiro. O
    // golpe que mataria derruba.
    void DefinirPisoDeVida(float Piso) { PisoDeVida = FMath::Max(0.f, Piso); }

    // Protegido: golpe nenhum tira vida (aguentou, dano 0; o AoReceber avisa para o brilho da proteção).
    void DefinirProtecao(bool bLigada) { bProtegido = bLigada; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EstaProtegido() const { return bProtegido; }

    // Sai da luta sem morrer (chefe que fugiu ou se rendeu): para a fase conta como caído, sem voar e sem AoMorrer.
    void SairDaLuta();

    // Vida nova (o Feiticeiro liberto), entre 1 e a máxima.
    void DefinirVida(float NovaVida) { Vida = FMath::Clamp(NovaVida, 1.f, VidaMaxima); }

    UFUNCTION(BlueprintCallable, Category = "Combate")
    void EncherChi() { Combo.Chi = PDS::Regras::ChiMaximo; }
    // O bastante para um poder, sem tirar de quem tem mais (o quarto selo da Torre).
    void GarantirChi(int32 Minimo) { Combo.Chi = FMath::Max(Combo.Chi, Minimo); }

    // ── Armadilhas do cenário (APDSArmadilha) ────────────────────────────────────────────
    // Como este lutador está chegando: voando de um arremesso, lançado por um golpe, ou andando.
    PDS::Regras::EComoChegou ComoEstaChegando() const;

    // Quem o arremessou ou lançou por último (o estilo da armadilha vai para ele), ou nulo.
    UPDSComponenteCombate* GetQuemMeJogou() const;

    // Quem o acertou ou arremessou por último, do outro lado, se foi há pouco (EmpurraoAindaConta), ou nulo. O diretor
    // dá a esse lutador os pontos do inimigo que o cenário matou.
    UPDSComponenteCombate* GetQuemMeEmpurrou() const;

    // O sino: tonto por `Segundos` (pode ser finalizado). Quem não pode ficar tonto, e todo chefe, só cambaleia.
    void Atordoar(float Segundos);

    // As raízes: preso no lugar por `Segundos`, de pé (cambaleando, sem agir).
    void Prender(float Segundos);

    // As correntes: quem chega voando fica enroscado por `Segundos` (para no ar e cai ali mesmo, tonto: pode ser finalizado).
    void Enroscar(float Segundos);

    // Intocável (finalizando, sendo finalizado, logo depois de levantar) ou com a proteção do chefe: o cenário não pega.
    bool EstaIntocavelOuProtegido() const { return Intocavel > 0.f || bProtegido; }

    // O pé deste lutador no Rastro de Brasa (Nucleo/PDSBrasa.h) e quando foi olhado por último, no tempo do jogo: quem mexe é o
    // APDSRastroDeBrasa. Mora aqui, e não no corredor, porque é um por inimigo.
    PDS::Regras::FPeNaBrasa PeNaBrasa;
    double PeNaBrasaEm = -1.0e6;

    // Pontos (com o multiplicador do combo) e chi de jogar alguém numa armadilha. Devolve os pontos.
    // bContaNasConquistas falso (o boneco da sala de treino): não mede a conquista "O Cenário Ajuda" nem a ficha.
    int32 GanharEstilo(const PDS::Regras::FArmadilha& Armadilha, bool bContaNasConquistas = true);

    bool EhChefe() const { return bChefe; }

    // O botão de agarrar está apertado (segurar perto do companheiro caído o levanta). Sair do Livre (golpe, apanhar,
    // defender) larga: é preciso apertar de novo.
    void DefinirSegurandoAgarrar(bool bSegurando) { bSegurandoAgarrar = bSegurando; }
    bool EstaSegurandoAgarrar() const { return bSegurandoAgarrar; }

    // Há um monge caído (morto, esperando renascer ou ser levantado) ao alcance de levantar (DistanciaParaLevantar).
    // Perto dele, o agarrar só segura: não arremessa a arma, não pega item nem soca.
    bool TemCompanheiroCaidoPerto() const;

    // Está levantando um companheiro agora (o diretor conta a ajuda): a pose de estender a mão no ABP.
    UFUNCTION(BlueprintPure, Category = "Combate|Juntos")
    bool EstaLevantandoCompanheiro() const { return bLevantandoCompanheiro; }
    void DefinirLevantandoCompanheiro(bool bLevantando) { bLevantandoCompanheiro = bLevantando; }

    // ── O caminho do monge ───────────────────────────────────────────────────────────────
    // Já ficou tonto alguma vez (o inimigo que cai depois disso conta como finalizado ou poupado).
    bool FicouTonto() const { return bFicouTonto; }

    // As melhorias compradas com experiência (vida, chi por acerto, Fúria mais longa, força). Chamar ao nascer,
    // antes de carregar o estado trazido da fase anterior; chamar de novo troca, não soma.
    void AplicarMelhorias(const PDS::Regras::FBonusDoMonge& Bonus);

    // Começa a parte deste monge no Golpe Conjunto: gasta o chi, fica parado e intocável até o fim do golpe.
    void FazerGolpeConjunto();

    // Há quantos segundos apertou o poder, e se tinha o chi cheio (o subsistema junta os pedidos dos monges).
    float GetPediuOPoderHa() const;
    bool TinhaChiCheioAoPedir() const { return bChiCheioAoPedir; }

    // Lê Data/Golpes.csv de novo (para ajustar a tabela sem fechar o editor).
    UFUNCTION(BlueprintCallable, Category = "Combate")
    bool RecarregarGolpes();

    // ── Leitura ──────────────────────────────────────────────────────────────────────────
    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetVida() const { return Vida; }

    // Seguros de chamar no Blueprint de animação com Use Multi Threaded Animation Update (funções thread-safe).
    UFUNCTION(BlueprintPure, Category = "Combate", meta = (BlueprintThreadSafe))
    EPDSEstado GetEstado() const { return Estado; }

    // Na Fúria o chi não enche: mostra o valor parado, mesmo no quadro em que algo tentou encher.
    UFUNCTION(BlueprintPure, Category = "Combate")
    int32 GetChi() const { return PDS::Regras::EstaNaFuria(Furia) ? FMath::Min(Combo.Chi, Furia.ChiParado) : Combo.Chi; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    int32 GetCombo() const { return Combo.Contagem; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    int64 GetPontos() const { return Combo.Pontos; }

    UFUNCTION(BlueprintPure, Category = "Combate", meta = (BlueprintThreadSafe))
    bool EstaVivo() const { return Estado != EPDSEstado::Morto && Estado != EPDSEstado::Finalizado; }

    // Quem este lutador está segurando (nulo se ninguém).
    UFUNCTION(BlueprintPure, Category = "Combate")
    AActor* GetPreso() const;

    // Há quanto tempo o golpe atual começou (0 sem golpe). A IA usa para "ver" o golpe no comecinho.
    UFUNCTION(BlueprintPure, Category = "Combate")
    float GetTempoNoGolpe() const { return bTemGolpe ? TempoNoGolpe : 0.f; }

    // O golpe em curso (a camada do corpo lê para ajustar o passo até o alvo e escolher onde o golpe pega).
    // Só vale com TemGolpe().
    const PDS::Regras::FGolpe& GetGolpeAtual() const { return GolpeAtual; }
    bool TemGolpe() const { return bTemGolpe; }

    // Está no meio de uma finalização (o corpo não cai solto: a finalização tem a sua animação).
    bool EstaSendoFinalizado() const { return Finalizador.IsValid(); }
    // Alguma câmera lenta de lutador (finalização ou esquiva) está no comando do mundo. A do diretor da fase cede.
    static bool AlgumaCameraLentaDeLutador(const UWorld* Mundo);

    // O golpe sendo preparado (antes de o acerto ligar): quanto falta, o preparo inteiro e o alcance. Falso fora do
    // preparo. O aviso de golpe pelas costas usa (Nucleo/PDSAvisoDeGolpe.h).
    bool LerPreparo(float& Restante, float& Total, float& Alcance) const;

    // Golpes deste lutador, lidos da tabela (a IA escolhe entre eles).
    const std::vector<PDS::Regras::FGolpe>& GetGolpes() const { return Golpes; }

    // Andar é permitido só livre ou defendendo (defendendo, só virar).
    UFUNCTION(BlueprintPure, Category = "Combate")
    bool PodeAndar() const { return Estado == EPDSEstado::Livre; }

    // Recebe um golpe já resolvido pelo atacante. Devolve o resultado das regras.
    PDS::Regras::FAcertoResultado ReceberGolpe(const PDS::Regras::FAcertoEntrada& Entrada, AActor* Origem);

    // Monta o retrato do alvo que as regras precisam, visto de quem ataca.
    PDS::Regras::FAlvo RetratoComoAlvo(const AActor* Atacante) const;

    // Um acerto indireto deste lutador (projétil, atropelo, queda do arremesso): conta no combo e nos pontos sem
    // encher chi, e treme a câmera.
    // bDoGolpeAtual: o tiro saiu do golpe que ainda corre (libera emendar). bEspecial: poder do monge (estilo).
    void RegistrarAcertoSemChi(AActor* Alvo, const PDS::Regras::FAcertoResultado& Resultado, bool bDoGolpeAtual = false,
        bool bEspecial = false);
    // Conta os golpes começados: o projétil guarda o do disparo.
    int32 GetNumeroDoGolpe() const { return NumeroDoGolpe; }

    // Foi finalizado por uma finalização com roteiro (as partes saem pelo roteiro, não pelo sorteio do sangue).
    bool FinalizadoComRoteiro() const { return bMorteNoRoteiro; }
    // Quem está sendo finalizado por este lutador agora (nulo fora da finalização com roteiro).
    UFUNCTION(BlueprintPure, Category = "Combate|Finalização")
    AActor* GetAlvoDaFinalizacao() const;
    PDS::Regras::ENatureza GetNaturezaDaFinalizacao() const { return NaturezaDaFinalizacao; }

    // O último golpe recebido (natureza, pé, especial) e de onde veio, para o sangue.
    const PDS::Regras::FAcertoEntrada& GetUltimoAcerto() const { return UltimoAcerto; }
    FVector GetDirecaoDoUltimoAcerto() const { return DirecaoDoUltimoAcerto; }
    // O acerto que está chegando é o baque na parede: o sangue e o corpo vão para longe dela, não de quem lançou.
    bool NoBaqueDaParede() const { return !DirecaoDoBaque.IsNearlyZero(); }

    // Liga o congelamento de acerto neste lutador por `Segundos` de tempo real.
    void Congelar(float Segundos);

    // ── A ficha da fase (tela de resultado, Nucleo/PDSResultado.h) ──────────────────────
    // O diretor zera no começo da fase; o combate e o diretor contam; os pontos saem da diferença.
    void ZerarFichaDaFase();
    PDS::Regras::FFichaDaFase FichaComPontos() const;

    UFUNCTION(BlueprintPure, Category = "Combate|Resultado")
    FPDSFichaDaFase GetFichaDaFase() const;

    PDS::Regras::FFichaDaFase Ficha;

    // Modo Aprendiz deste monge (o diretor liga ao começar a fase, pela escolha do jogador).
    void DefinirAprendiz(bool bLigar) { bAprendiz = bLigar && Lado == EPDSLado::Jogador; }

    UFUNCTION(BlueprintPure, Category = "Combate")
    bool EhAprendiz() const { return bAprendiz; }

    // O golpe da mão que deu o último AoAcertar (soco1, chute, joelhada...); None para projétil e arremesso.
    // Os desafios da sala de treino leem no AoAcertar.
    UFUNCTION(BlueprintPure, Category = "Combate")
    FName GetGolpeDoUltimoAcerto() const { return GolpeDoUltimoAcerto; }

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;

private:
    void MudarEstado(EPDSEstado Novo);
    void AtualizarGolpe(float DeltaTime);
    void ProcurarAcertos();
    void Disparar();
    void AtualizarCorpo();
    void InterromperGolpe();
    void TocarMontagem(UAnimMontage* Montagem, float Duracao);
    // O tranco de quem apanha: já no quadro do golpe, sem entrada suave (a pausa do impacto a seguraria).
    void TocarTranco(PDS::Regras::EReacaoDoCorpo Qual);
    // O corpo treme enquanto a pausa do impacto dura; acabada, volta ao lugar.
    void Tremer();
    void AjustarRitmoDoGolpe(bool bAntesDoAcerto);
    void TocarPose();

    // Agarrão e finalização (PDSComponenteCombateAgarrao.cpp).
    // s até a joelhada em curso acabar: martelar o chute não encavala joelhadas (no tempo do lutador, congelamento junto).
    float JoelhadaRestante = 0.f;
    // Quem agarrar: o tonto primeiro (finalização), depois quem dá para segurar, e só então o mais perto.
    UPDSComponenteCombate* AcharQuemAgarrar() const;
    // Este lutador visto por quem quer agarrá-lo (a regra do núcleo decide entre soco, agarrão e finalização).
    PDS::Regras::FAlvoDoAgarrao RetratoParaAgarrar() const;
    void ComecarAgarrao(UPDSComponenteCombate* Alvo);
    void AtualizarAgarrao(float DeltaTime);
    void Joelhada();
    void Arremessar();
    void SoltarPreso();
    void SerAgarrado(UPDSComponenteCombate* Quem);
    void SerSolto();
    void SerArremessado(UPDSComponenteCombate* Quem, const FVector& Direcao);
    void AtualizarArremessado();
    void Finalizar(UPDSComponenteCombate* Alvo, PDS::Regras::EComandoDeFinalizacao Comando = PDS::Regras::EComandoDeFinalizacao::Agarrar);
    PDS::Regras::EComandoDeFinalizacao ComandoContra(const UPDSComponenteCombate* Alvo, bool bEspecial) const;
    // O especial perto de um tonto, com chi para a finalização de chi: finaliza. Falso se não deu.
    bool TentarFinalizacaoDeChi();
    void AvancarFinalizacao(float DeltaTime);
    // Finalização usando o cenário: a armadilha perto do alvo que tem linha com este Lugar (e a linha).
    APDSArmadilhaDoCenario* AcharLugarDaFinalizacao(const UPDSComponenteCombate& Alvo, PDS::Regras::EComandoDeFinalizacao Comando,
        const PDS::Regras::FFinalizacao*& Saida) const;
    // Este tonto está perto de uma armadilha onde se finaliza (para a dica; quem escolhe é o monge, ao agarrar).
    bool TemLugarParaFinalizar() const;
    void ComecarNoLugar(UPDSComponenteCombate& Alvo, APDSArmadilhaDoCenario& Lugar);
    void AvancarNoLugar();
    void LigarCameraLenta(bool bLigar);
    // Outro lutador ainda com o mundo lento (duas finalizações juntas no cooperativo): só o último volta o ritmo.
    bool OutroComCameraLenta() const;
    bool RecarregarFinalizacoes();
    void SerFinalizado(UPDSComponenteCombate* Quem);
    void MorrerNaFinalizacao();
    void Encarar(const AActor* Outro);
    void TocarUmaVez(UAnimMontage* Montagem);
    void DescongelarTudo();
    PDS::Regras::FDificuldade DificuldadeDasRegras() const;
    const PDS::Regras::FGolpe* AcharGolpe(FName Golpe) const;
    ACharacter* GetPersonagem() const;
    UCharacterMovementComponent* GetMovimento() const;
    // No ar de verdade: caindo e longe do chão. O empurrão no chão (LaunchCharacter sem subida) e a esquiva põem o
    // boneco em MOVE_Falling por uns quadros, mais o congelamento; só o IsFalling() fazia o golpe seguinte virar
    // malabarismo, o soco virar chute aéreo e a Fúria cair.
    bool EstaNoAr() const;

    // Golpes deste lutador. Vetor do C++ padrão, não TMap: os contêineres da Unreal movem os itens copiando
    // bytes, e o std::string de dentro do FGolpe não aguenta isso.
    std::vector<PDS::Regras::FGolpe> Golpes;

    UPROPERTY(VisibleInstanceOnly, Category = "Combate|Estado")
    float Vida = 100.f;

    UPROPERTY(VisibleInstanceOnly, Category = "Combate|Estado")
    EPDSEstado Estado = EPDSEstado::Livre;

    UPROPERTY(VisibleInstanceOnly, Category = "Combate|Estado")
    float TempoNoEstado = 0.f;

    PDS::Regras::FGolpe GolpeAtual;
    bool bTemGolpe = false;
    float TempoNoGolpe = 0.f;
    bool bAcertouNoGolpe = false;
    // A montagem do golpe em curso (só com InstanteDoAcerto) e se ela ainda está no ritmo do preparo.
    UPROPERTY(Transient)
    TObjectPtr<UAnimMontage> MontagemDoGolpe = nullptr;
    float InstanteDoGolpe = 0.f;
    bool bRitmoDoPreparo = false;
    UPROPERTY(Transient)
    TObjectPtr<UAnimMontage> PoseAtual = nullptr;
    bool bSocoGuardado = false;      // soco apertado cedo, à espera da recuperação (GuardaOSoco)
    int32 NumeroDoGolpe = 0;
    bool bDisparouNoGolpe = false;
    float ProximoTique = 0.f;
    TArray<TWeakObjectPtr<AActor>> AtingidosNoTique;
    // Os vasos que este golpe já acertou (zera só no começo do golpe, não a cada tique do giro).
    TArray<TWeakObjectPtr<AActor>> VasosNoGolpe;
    // O texto do golpe ("LANÇOU!") já saiu neste golpe: o giro que pega três numa passada escreve uma vez só.
    bool bTextoDoGolpeDado = false;

    PDS::Regras::FCombo Combo;
    PDS::Regras::FAcertoEntrada UltimoAcerto;

    // A arma na mão (membro simples: o FArma tem std::string).
    PDS::Regras::FArma ArmaSegurada;
    PDS::Regras::FArmaNaMao ArmaNaMao;
    UPROPERTY(Transient)
    TSubclassOf<APDSArmaNoChao> ClasseDaArma;
    bool bArmaGastaNoGolpe = false;
    bool BateComArma() const;
    void ArremessarArmaDaMao();
    void SoltarArma();
    void QuebrarArma();
    // Finalizações (vetor do C++ padrão: o FFinalizacao tem std::string) e o roteiro rodando em quem finaliza.
    std::vector<PDS::Regras::FFinalizacao> Finalizacoes;
    PDS::Regras::FRoteiro Roteiro;
    bool bComRoteiro = false;
    bool bCameraLentaLigada = false;
    TWeakObjectPtr<UPDSComponenteCombate> AlvoDaFinalizacao;
    // Finalização usando o cenário: de onde os dois saíram, onde param junto da armadilha e onde o alvo cai.
    TWeakObjectPtr<APDSArmadilhaDoCenario> LugarDaFinalizacao;
    FTransform EuNoComeco, EuNoLugar, EleNoComeco, EleNoLugar;
    FVector PontoNoLugar = FVector::ZeroVector;
    bool bSoltouNoLugar = false;
    // Em quem é finalizado: quem manda na morte é o roteiro de quem finaliza.
    bool bMorteNoRoteiro = false;
    PDS::Regras::ENatureza NaturezaDaFinalizacao = PDS::Regras::ENatureza::Pancada;
    FVector DirecaoDoUltimoAcerto = FVector::ZeroVector;

    // Poderes (vetor do C++ padrão: o FPoder tem std::string) e Fúria.
    std::vector<PDS::Regras::FPoder> Poderes;
    PDS::Regras::FFuria Furia;
    bool bSegurandoFuria = false;
    // Em inimigo: quem dos monges bateu por último e a corrente do ataque em dupla.
    PDS::Regras::FDupla Dupla;
    // Em monge: a corrida. A velocidade de andar é lida do movimento no primeiro quadro (o que o Blueprint afinou).
    PDS::Regras::FCorrida Corrida;
    float ForcaDoEmpurrao = 0.f;
    float VelocidadeDeAndar = -1.f;
    float RazaoDeCorrida = 1.f;
    FName LutadorDaCorrida;
    // Para não correr parado contra o limite da arena: onde o monge estava no quadro anterior e há quanto tempo ele
    // empurra sem andar de verdade.
    FVector PosicaoDaCorrida = FVector::ZeroVector;
    bool bTemPosicaoDaCorrida = false;
    float TempoSemAndar = 0.f;
    void AtualizarCorrida(float DeltaTime);
    // O golpe do botão: a investida se está correndo (e tem a investida), e a corrida para.
    FName GolpeDoBotao(bool bChute, bool bNoAr);
    bool bAtravessando = false;
    void AtualizarFuria(float DeltaTime);
    // Acaba com a Fúria já (morte, finalizado, renascer) e avisa a interface.
    void PararFuria();
    void AtualizarAtravessar();
    int32 FaseDaPartida() const;
    // O mapa é a sala de treino (o diretor dele tem a fase 0): o boneco não conta para as conquistas.
    bool NaSalaDeTreino() const;
    // O "negado" do especial: o evento e o som (só no monge).
    void NegarEspecial();
    // O projétil que volta (Bastão Eco) ainda no ar: outro só sai quando este voltar.
    TWeakObjectPtr<APDSProjetil> BastaoNoAr;

    // Nota de estilo.
    PDS::Regras::FMedidorDeEstilo Estilo;
    void AvisarSeANotaMudou(PDS::Regras::ENotaDeEstilo Antes);

    // Esquiva.
    PDS::Regras::FEsquiva Esquiva;
    // Aparar: a janela aberta ao começar a defender.
    PDS::Regras::FAparar EstadoDoAparar;
    // Postura: enche a cada golpe defendido; cheia, a guarda quebra.
    PDS::Regras::FPostura Postura;
    // Os golpes seguidos que o monge levou sem respirar: o quarto derruba (Nucleo/PDSReacao.h).
    PDS::Regras::FAperto Aperto;
    // O monge segura o botão de defesa: ao voltar a ficar livre (depois da guarda quebrada, de apanhar), defende de
    // novo sem abrir a janela de aparar.
    bool bDefesaSegura = false;
    // Quiques deste voo (parede e chão), e o cravado que quica ao tocar o chão.
    PDS::Regras::FQuique Quique;
    FVector VelocidadeDoVoo = FVector::ZeroVector;     // a do quadro anterior, no voo
    FVector DirecaoDoBaque = FVector::ZeroVector;      // a normal da parede, só durante o ReceberGolpe do baque
    void QuicarNaParedeSePrecisar();
    void CreditarQuique(UPDSComponenteCombate* Lancador, float Dano);
    // Pisões levados nesta queda (Nucleo/PDSPisao.h); zera a cada vez que cai.
    int32 PisoesNestaQueda = 0;
    // Os caídos à frente que ainda aguentam pisão, relativos a este lutador (para o chute virar pisão).
    std::vector<PDS::Regras::FPlano> CaidosPerto() const;
    FVector DirecaoDaEsquiva = FVector::ZeroVector;
    bool bLentaDaEsquiva = false;
    FTimerHandle TimerDaEsquiva;
    void AtualizarEsquiva(float DeltaTime);
    void AtualizarProvocacao(float DeltaTime);
    PDS::Regras::FProvocacao Provocacao;
    void CameraLentaDaEsquiva();

    bool bSegurandoAgarrar = false;
    bool bLevantandoCompanheiro = false;

    // Caminho do monge.
    bool bFicouTonto = false;
    float VidaMaximaBase = -1.f;
    int32 ChiExtraPorAcerto = 0;
    float FuriaExtra = 0.f;
    float MultiplicadorDeDano = 1.f;
    // RegistrarAcerto do núcleo mais o chi extra das melhorias.
    void SomarAcerto(float DanoAplicado, bool bEncheChi);

    // Armadilhas: duração do tonto ou do preso fora do padrão (0 = a do núcleo), e quem me lançou por golpe.
    float DuracaoForcada = 0.f;
    TWeakObjectPtr<UPDSComponenteCombate> QuemMeLancou;
    // O último empurrão de um lutador do outro lado (golpe que pegou ou arremesso) e quando, no tempo do jogo.
    TWeakObjectPtr<UPDSComponenteCombate> QuemMeEmpurrou;
    double EmpurradoEm = -1.0e9;
    void LembrarEmpurrao(UPDSComponenteCombate* Quem);

    // Chefes e Golpe Conjunto.
    float PisoDeVida = 0.f;
    int64 PontosNoComecoDaFase = 0;
    FName GolpeDoUltimoAcerto;
    bool bAprendiz = false;
    bool bProtegido = false;
    bool bNoConjunto = false;
    double PediuOPoderEm = -1.0e9;
    bool bChiCheioAoPedir = false;

    // Agarrão: os dois lados se conhecem; o arremessado lembra quem o jogou e em quem já bateu no voo.
    float Intocavel = 0.f;
    bool bFoiFinalizado = false;

    TWeakObjectPtr<UPDSComponenteCombate> Preso;
    TWeakObjectPtr<UPDSComponenteCombate> Captor;
    TWeakObjectPtr<UPDSComponenteCombate> Arremessador;
    TWeakObjectPtr<UPDSComponenteCombate> Finalizador;
    TArray<TWeakObjectPtr<AActor>> Atropelados;
    PDS::Regras::FAgarrao Agarrao;
    FVector Mira = FVector::ZeroVector;
    // Para onde o monge olhava quando a mira foi para o lado de agora (o "trás + RT", Nucleo/PDSPoderes.h).
    PDS::Regras::FOlharAntesDaMira OlharDaMira;
    float GravidadeNormal = 1.f;
    FTimerHandle TimerCongelamento;
    // A reação ao golpe (Nucleo/PDSReacao.h).
    UPROPERTY(Transient)
    TObjectPtr<UAnimMontage> TrancoAtual = nullptr;
    int UltimoTranco = -1;
    bool bPoseDepoisDaPausa = false;    // lançado ou morto: a pose de voo espera a pausa do impacto
    int QuadroDaTremida = -1;           // -1: não treme
    float PausaDaTremida = 0.f;
    float DanoDaTremida = 0.f;
};
