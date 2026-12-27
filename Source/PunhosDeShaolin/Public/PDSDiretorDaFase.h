// PUNHOS DE SHAOLIN — o diretor da fase: um ator posto no mapa no começo da fase, olhando para onde ela anda.
//
// Lê Data/Fases.csv e Data/Ondas.csv e segue as regras do núcleo (Nucleo/PDSFase.h): quando o jogador mais adiantado
// passa da distância da onda, tranca a arena, faz os inimigos entrarem pelos dois lados e, quando todos caem, libera.
// Cuida também das vidas (renascer, fim de jogo), dos pontos por inimigo e dos itens que caem.
//
// Eixo da fase: o X do diretor (a seta dele no editor). Distâncias da tabela contam a partir do diretor.
//
// A câmera é uma só para até 4 jogadores (a do diretor): olha o meio do grupo, se afasta quando ele se espalha, e
// ninguém se afasta do resto a ponto de sumir da tela (regras em Nucleo/PDSCamera.h). Quem entra no meio da fase
// nasce perto do grupo, intocável por 2 s.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSCamera.h"
#include "PDSCameraLenta.h"
#include "PDSCaminhoDaFase.h"
#include "PDSContinuar.h"
#include "PDSDesafioDoDia.h"
#include "PDSElites.h"
#include "PDSFase.h"
#include "PDSHistoria.h"
#include "PDSJuntos.h"
#include "PDSProgresso.h"
#include "PDSResultado.h"
#include "PDSSantuario.h"
#include "PDSDesafioDosQuatro.h"
#include "PDSSobrevivencia.h"
#include "PDSTipos.h"
#include "PDSDiretorDaFase.generated.h"

class APDSInimigo;
class APDSArmaNoChao;
class APDSBarreira;
enum class EPDSQuandoCai : uint8;
class APDSItem;
class APDSLutador;
class ULevelStreamingDynamic;
class UPDSComponenteTrilha;
class UArrowComponent;
class UCameraComponent;
class USplineComponent;

// Vidas e morte de cada jogador nesta fase (C++ puro, fora da classe: a UHT não precisa vê-lo).
struct FPDSRegistroDoJogador
{
    int32 Vidas = PDS::Regras::VidasIniciais;
    float TempoMorto = 0.f;
    bool bMorteContada = false;
    bool bDicaDoCaidoDada = false;  // a dica de levantar já foi pedida nesta queda
    bool bEntrouDepoisDoFim = false; // entrou com a fase já vencida (na cena do fim): fica fora dos destaques
    // Sem vidas: o companheiro pode levantá-lo (Nucleo/PDSJuntos.h).
    PDS::Regras::FLevantar Levantar;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoOnda, int32, Onda, int32, Total);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoFase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoJogador, APDSLutador*, Jogador);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoComecarCena, FName, Cena, FText, Titulo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoFala, FName, Quem, FText, Texto, float, Duracao);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoFimDaCena, FName, Cena, bool, bPulou);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoResultado, const TArray<FPDSFichaDaFase>&, Fichas, const TArray<FPDSDestaque>&, Destaques);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoTempoDaFase, float, Tempo, EPDSMedalha, Medalha, bool, bRecorde);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoMongePronto, int32, Jogador);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoSeguirNoSantuario, int32, Jogador, bool, bSeguiu);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoConfirmarNoSantuario, int32, Jogador);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoEscolherNoSantuario, int32, Jogador, FVector2D, Direcao);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoFimDaSobrevivencia, int32, Vencidas, int64, Pontos, bool, bRecorde);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoChefeDoDesafio, int32, Numero, FName, Chefe);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoFimDosQuatro, bool, bVenceu, int32, Chefes, float, Tempo, bool, bRecorde);

UCLASS()
class PUNHOSDESHAOLIN_API APDSDiretorDaFase : public AActor
{
    GENERATED_BODY()

public:
    APDSDiretorDaFase();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fase")
    TObjectPtr<UArrowComponent> Seta;

    // A câmera de todos.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Câmera")
    TObjectPtr<UCameraComponent> Camera;

    // A trilha que acompanha a luta (as 5 camadas ligadas no Blueprint).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Som")
    TObjectPtr<UPDSComponenteTrilha> Trilha;

    // O caminho da fase com curva e desnível (Nucleo/PDSCaminhoDaFase.h, mudança C do plano de produção). Os pontos
    // se editam no mapa, da entrada ao fim, a partir do diretor. Só vale com bCaminhoComCurva; desligado, a fase é a
    // reta de sempre, na seta do diretor.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fase")
    TObjectPtr<USplineComponent> Caminho;

    // Liga o Caminho. O log do Play avisa o que o caminho não pode ter (quina, curva fechada, ladeira, arena torta).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase")
    bool bCaminhoComCurva = false;

    // Desligada, cada lutador usa a própria câmera (só para ensaio com um jogador).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    bool bCameraDoGrupo = true;

    // A câmera lenta do fim (Nucleo/PDSCameraLenta.h): o chefe que cai ganha a volta da câmera em câmera lenta, e
    // a fase espera ela acabar; o último inimigo de cada arena, uma câmera lenta curta. Desligue para ensaiar.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    bool bCameraLentaNoFim = true;

    // Graus para baixo (a mesma do lutador: alta, de lado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float InclinacaoDaCamera = -28.f;

    // Altura acima do chão do ponto que a câmera olha (cm): o peito, não os pés.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Câmera")
    float AlturaDoOlhar = 100.f;

    // Linha de Data/Fases.csv (0 = sala de treino, sem ondas).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase")
    int32 Fase = 1;

    // ── O caminho contínuo (PC-100) ─────────────────────────────────────────────────────
    // O mapa que entra em segundo plano assim que esta fase começa (já se vê adiante), e onde fica o zero dele, contado do zero
    // deste mapa.
    // Vazio, ou com defeito: a próxima fase abre como sempre, com a tela de carregamento.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Caminho contínuo")
    TSoftObjectPtr<UWorld> LugarSeguinte;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Caminho contínuo")
    FTransform OndeFicaOLugar;

    // Este diretor cuida só do caminho até a fase dele (a descida com os sinos): sem ondas, sem medalha. Quando o último do
    // grupo chega ao fim, o diretor da fase de verdade assume.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Caminho contínuo")
    bool bPassagem = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Caminho contínuo", meta = (EditCondition = "bPassagem"))
    float ComprimentoDaPassagem = 0.f;

    // Blueprint de cada lutador da tabela (sombra → BP_Sombra). Tipo sem Blueprint nasce como APDSInimigo puro.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase")
    TMap<FName, TSubclassOf<APDSInimigo>> Inimigos;

    // O que fecha o caminho à vista quando a luta tranca (coluna Barreira da Data/Ondas.csv). Vazio: não aparece nada.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase")
    TSubclassOf<APDSBarreira> ClasseDaBarreira;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Itens")
    TSubclassOf<APDSItem> ClasseDoCha;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Itens")
    TSubclassOf<APDSItem> ClasseDoPergaminho;

    // Blueprint de cada arma de Data/Armas.csv (bastaoDeTreino → BP_Arma_Bastao). O inimigo comum às vezes larga
    // uma arma da fase; arma sem Blueprint não cai (o ator puro não tem malha).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Itens")
    TMap<FName, TSubclassOf<APDSArmaNoChao>> Armas;

    // Largura do chão (cm, de lado a lado do eixo): os inimigos nascem espalhados nela.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase", meta = (ClampMin = "100"))
    float ProfundidadeDaArena = 900.f;

    // Quanto fora da arena os inimigos nascem (cm), para entrarem andando.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase", meta = (ClampMin = "0"))
    float DistanciaDeEntrada = 150.f;

    // Altura acima do diretor onde os lutadores nascem (cm): o diretor fica no chão.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase")
    float AlturaDeNascimento = 100.f;

    // Segundos entre "fase concluída" e abrir a próxima (a tela de vitória da fase cabe aqui).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase", meta = (ClampMin = "0"))
    float TempoAteAProximaFase = 4.f;

    // Desenha a arena trancada e as distâncias das ondas.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fase")
    bool bMostrarArena = false;

    // ── Eventos (interface, som, música) ────────────────────────────────────────────────
    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoOnda AoOndaComecar;

    // A onda caiu: "siga".
    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoOnda AoOndaVencida;

    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoFase AoCaminhoLivre;

    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoFase AoFaseConcluida;

    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoFase AoFimDeJogo;

    // Todos caíram sem vidas na história: a tela "CONTINUAR?" com a contagem (Nucleo/PDSContinuar.h). Se ninguém
    // apertar Start até o zero, vem o AoFimDeJogo de sempre.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Continuar")
    FPDSAoFase AoAbrirContinuar;

    // Alguém apertou Start: o grupo volta de vida cheia e vidas do começo, com os pontos zerados.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Continuar")
    FPDSAoFase AoContinuar;

    // O número grande da tela (10, 9... 1); 0 com a tela fechada.
    UFUNCTION(BlueprintPure, Category = "Fase|Continuar")
    int32 GetNumeroDoContinuar() const { return PDS::Regras::NumeroDoContinuar(Continuar); }

    UFUNCTION(BlueprintPure, Category = "Fase|Continuar")
    bool EstaNoContinuar() const { return Continuar.Aberto; }

    // Quantas vezes o grupo continuou nesta fase.
    UFUNCTION(BlueprintPure, Category = "Fase|Continuar")
    int32 GetContinuacoes() const { return Continuar.Usados; }

    // O Start de qualquer jogador com a tela aberta (o modo de luta encaminha). Falso se não havia o que aceitar.
    UFUNCTION(BlueprintCallable, Category = "Fase|Continuar")
    bool AceitarContinuar();

    // O Continuar foi aceito há menos de JanelaDoStartDoContinuar (tempo real): o Start de outro jogador, apertado
    // junto, não abre a pausa logo depois que a luta volta (o modo de luta ignora o Start nessa janela).
    bool ContinuouHaPouco() const;

    // Saindo da fase (pela pausa) com a contagem aberta: o fim de jogo vale na hora (recordes e placar).
    UFUNCTION(BlueprintCallable, Category = "Fase|Continuar")
    void DesistirDoContinuar();

    // Saindo da partida pela pausa (Recomeçar ou Voltar ao menu): com a contagem aberta, o DesistirDoContinuar; na
    // arena no meio da luta, a partida vale como um fim de jogo (recorde e placar), sem as telas do fim.
    UFUNCTION(BlueprintCallable, Category = "Fase|Continuar")
    void SairDaPartida();

    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoJogador AoJogadorRenascer;

    // Um companheiro levantou este monge, que estava sem vidas.
    UPROPERTY(BlueprintAssignable, Category = "Fase")
    FPDSAoJogador AoJogadorLevantado;

    // De 0 a 1: quanto falta para o monge caído levantar (o círculo sobre ele). 0 se não está caído sem vidas.
    UFUNCTION(BlueprintPure, Category = "Fase")
    float GetProgressoParaLevantar(APDSLutador* Jogador) const;

    // ── Cenas da história (Data/Cenas.csv e Data/Falas.csv; regras em Nucleo/PDSHistoria.h) ──
    // Desligado, a fase não toca cena nenhuma (bom para testar a luta).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|História")
    bool bTocarCenas = true;

    // A cena começou: o Blueprint toca o Level Sequence dela (L_Cena_1_2 para a "1.2"; sem sequência, só legendas).
    UPROPERTY(BlueprintAssignable, Category = "Fase|História")
    FPDSAoComecarCena AoComecarCena;

    // O Blueprint liga no AoComecarCena quando a cena tem câmera própria (Level Sequence com corte de câmera, a câmera
    // próxima nos monges): o diretor para de mexer na câmera e na vista dos jogadores até a história acabar. Volta a
    // desligado sozinho no fim.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fase|História")
    bool bCenaComCameraPropria = false;

    // Uma legenda: quem fala (long, shen, wu, kuro, feiticeiro, almas), o texto e quanto tempo fica.
    UPROPERTY(BlueprintAssignable, Category = "Fase|História")
    FPDSAoFala AoFala;

    // O nome para a legenda ("Mestre Wu"), de Data/QuemFala.csv; sem linha, o próprio id.
    UFUNCTION(BlueprintPure, Category = "Fase|História")
    FText GetNomeDeQuemFala(FName Quem) const;

    // A cena acabou (ou foi pulada): o Blueprint para a sequência e tira a legenda.
    UPROPERTY(BlueprintAssignable, Category = "Fase|História")
    FPDSAoFimDaCena AoFimDaCena;

    UFUNCTION(BlueprintPure, Category = "Fase|História")
    bool EstaNaHistoria() const { return bNaHistoria; }

    // A luta está parada: cena que para a luta (a da transformação do chefe não para), resultado, santuário, a saída
    // para a próxima fase ou a tela CONTINUAR?. O relógio das medalhas e as dicas some nisso (EstaNaHistoria não
    // basta: na transformação a história roda e a luta segue).
    UFUNCTION(BlueprintPure, Category = "Fase")
    bool EstaComALutaParada() const;

    // De 0 a 1: o círculo de "segure para pular".
    UFUNCTION(BlueprintPure, Category = "Fase|História")
    float GetFracaoDoPular() const;

    // Um botão de um monge (pelo subsistema): na cena, adianta a fala; no resultado, marca o monge como pronto.
    void ApertouNaHistoria(APDSLutador* Monge, EPDSToqueNaHistoria Toque, FVector2D Direcao);

    // ── Resultado da fase (Data/Destaques.csv; regras em Nucleo/PDSResultado.h) ─────────
    // Depois da cena do fim: as fichas dos monges e os destaques. O Blueprint abre o WBP_Resultado.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Resultado")
    FPDSAoResultado AoResultado;

    // Logo antes do AoResultado: o tempo de luta da fase, a medalha e se bateu o recorde (Nucleo/PDSMedalhas.h).
    UPROPERTY(BlueprintAssignable, Category = "Fase|Resultado")
    FPDSAoTempoDaFase AoTempoDaFase;

    // O relógio da luta: só anda com a luta correndo (não nas cenas que param a luta, no resultado nem na pausa).
    UFUNCTION(BlueprintPure, Category = "Fase|Resultado")
    float GetTempoDeLuta() const { return TempoDeLuta; }

    // Um monge confirmou (o "pronto" ao lado da ficha dele).
    UPROPERTY(BlueprintAssignable, Category = "Fase|Resultado")
    FPDSAoMongePronto AoMongePronto;

    // Todos prontos (ou o tempo acabou): o Blueprint fecha a tela; a próxima fase vem em seguida.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Resultado")
    FPDSAoFase AoFecharResultado;

    UFUNCTION(BlueprintPure, Category = "Fase|Resultado")
    bool EstaNoResultado() const { return bNoResultado; }

    UFUNCTION(BlueprintPure, Category = "Fase|Resultado")
    bool EstaProntoNoResultado(int32 Jogador) const;

    // Segundos até a tela seguir sozinha.
    UFUNCTION(BlueprintPure, Category = "Fase|Resultado")
    float GetTempoQueFaltaNoResultado() const;

    // ── Santuário entre as fases (Nucleo/PDSSantuario.h) ───────────────────────────────────
    // Depois do resultado de uma fase da história com próxima: o Blueprint abre o WBP_Santuario (as melhorias da
    // instância: GetMelhorias, ComprarMelhoria...). Sem santuário, a próxima fase vem como antes.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Santuário")
    FPDSAoFase AoAbrirSantuario;

    // Um jogador seguiu (bSeguiu) ou voltou atrás para comprar mais.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Santuário")
    FPDSAoSeguirNoSantuario AoSeguirNoSantuario;

    // Todos seguiram (ou o tempo acabou): o Blueprint fecha a tela; a próxima fase abre em seguida.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Santuário")
    FPDSAoFase AoFecharSantuario;

    // Os botões de cada monge no santuário (cada um na sua coluna, sem disputar o foco da interface): o direcional
    // escolhe a melhoria (um peteleco por vez), soco ou pulo compra a escolhida. Agarrar segue ou volta atrás aqui no
    // C++ (chega pelo AoSeguirNoSantuario).
    UPROPERTY(BlueprintAssignable, Category = "Fase|Santuário")
    FPDSAoEscolherNoSantuario AoEscolherNoSantuario;

    UPROPERTY(BlueprintAssignable, Category = "Fase|Santuário")
    FPDSAoConfirmarNoSantuario AoConfirmarNoSantuario;

    // Apertou "Seguir" sem escolher a habilidade deste santuário: a tela avisa, e apertando de novo ele segue sem ela.
    UPROPERTY(BlueprintAssignable, Category = "Fase|Santuário")
    FPDSAoConfirmarNoSantuario AoAvisarNoSantuario;

    // Já escolheu a habilidade do santuário de agora? Verdadeiro também quando não há o que escolher.
    UFUNCTION(BlueprintPure, Category = "Fase|Santuário")
    bool EscolheuNoSantuario(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Fase|Santuário")
    bool EstaNoSantuario() const { return bNoSantuario; }

    // O botão "Seguir" do jogador (0 a 3). Falso se não mudou nada.
    UFUNCTION(BlueprintCallable, Category = "Fase|Santuário")
    bool SeguirDoSantuario(int32 Jogador);

    // Voltar atrás depois de seguir, para comprar mais (enquanto os outros não seguiram).
    UFUNCTION(BlueprintCallable, Category = "Fase|Santuário")
    bool VoltarAoSantuario(int32 Jogador);

    UFUNCTION(BlueprintPure, Category = "Fase|Santuário")
    bool JaSeguiuDoSantuario(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Fase|Santuário")
    bool EstaPresenteNoSantuario(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Fase|Santuário")
    float GetTempoQueFaltaNoSantuario() const;

    // ── Sobrevivência (Data/Sobrevivencia.csv; regras em Nucleo/PDSSobrevivencia.h) ─────
    // Ligado no diretor do mapa L_Sobrevivencia: a arena fica trancada e as ondas não acabam. A fase dele é a
    // FaseDaSobrevivencia (10). AoOndaComecar e AoOndaVencida valem aqui também (o total vem 0).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fase|Sobrevivência")
    bool bSobrevivencia = false;

    // Todos sem vidas: quantas ondas venceram, os pontos do grupo e se bateu o recorde (vem antes do AoFimDeJogo).
    UPROPERTY(BlueprintAssignable, Category = "Fase|Sobrevivência")
    FPDSAoFimDaSobrevivencia AoFimDaSobrevivencia;

    UFUNCTION(BlueprintPure, Category = "Fase|Sobrevivência")
    int32 GetOndaDaSobrevivencia() const { return EstadoDaSobrevivencia.Onda; }

    // Segundos até a próxima onda (0 lutando).
    UFUNCTION(BlueprintPure, Category = "Fase|Sobrevivência")
    float GetDescansoQueFalta() const;

    // ── Desafio dos Quatro (Nucleo/PDSDesafioDosQuatro.h) ────────────────────────────────
    // No mesmo diretor da arena: liga sozinho quando a instância abriu o desafio. Os quatro chefes, um de cada vez.
    UFUNCTION(BlueprintPure, Category = "Fase|Desafio dos Quatro")
    bool EhDesafioDosQuatro() const { return bDesafioDosQuatro; }

    // O chefe que entra agora (1 a 4) e o id dele: o HUD anuncia "2 de 4: Grão-Presa".
    UPROPERTY(BlueprintAssignable, Category = "Fase|Desafio dos Quatro")
    FPDSAoChefeDoDesafio AoChefeDoDesafio;

    // Venceu os quatro (sem AoFimDeJogo), ou todos sem vidas: aí o AoFimDeJogo vem logo depois, e a tela do fim de jogo
    // comum não abre no desafio (EhDesafioDosQuatro).
    UPROPERTY(BlueprintAssignable, Category = "Fase|Desafio dos Quatro")
    FPDSAoFimDosQuatro AoFimDosQuatro;

    // O relógio do HUD: só o tempo de luta.
    UFUNCTION(BlueprintPure, Category = "Fase|Desafio dos Quatro")
    float GetTempoDosQuatro() const { return EstadoDosQuatro.TempoDeLuta; }

    // Segundos até o próximo chefe (0 lutando).
    UFUNCTION(BlueprintPure, Category = "Fase|Desafio dos Quatro")
    float GetDescansoDosQuatro() const;

    // ── Comandos e leitura ──────────────────────────────────────────────────────────────
    // Tentar de novo: abre o mesmo mapa (a fase começa do zero, com 3 vidas).
    UFUNCTION(BlueprintCallable, Category = "Fase")
    void RecomecarFase();

    // Desistir: volta ao menu (Esc na tela de fim de jogo).
    UFUNCTION(BlueprintCallable, Category = "Fase")
    void IrParaMenu();

    UFUNCTION(BlueprintPure, Category = "Fase")
    int32 GetVidas(const APDSLutador* Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Fase")
    FText GetNomeDaFase() const { return NomeDaFase; }

    UFUNCTION(BlueprintPure, Category = "Fase")
    int32 GetOnda() const { return Estado.Onda; }

    UFUNCTION(BlueprintPure, Category = "Fase")
    int32 GetTotalDeOndas() const { return static_cast<int32>(Ondas.size()); }

    UFUNCTION(BlueprintPure, Category = "Fase")
    bool EstaTrancada() const { return Estado.Travado; }

    // ── O caminho vivo (docs/caminho-vivo.md) ────────────────────────────────────────────
    // Uma luta está correndo sem trancar a arena.
    UFUNCTION(BlueprintPure, Category = "Fase|Caminho vivo")
    bool EstaNaLutaSolta() const { return Estado.Solta; }

    // A fase não conta "ONDA 1/5".
    UFUNCTION(BlueprintPure, Category = "Fase|Caminho vivo")
    bool EhFaseViva() const { return bFaseViva; }

    // cm do monge mais adiantado, do início da fase.
    UFUNCTION(BlueprintPure, Category = "Fase|Caminho vivo")
    float GetAvancoDoGrupo() const { return AvancoDoGrupo; }

    // O diretor que manda na luta agora. Todos perguntam por aqui: com duas fases no mundo (PC-100), só um está acordado.
    static APDSDiretorDaFase* Acordado(const UObject* Contexto);

    // O diretor de uma fase que entrou no mundo com outra ainda em jogo nasce dormindo: não lê, não ouve e não anda.
    UFUNCTION(BlueprintPure, Category = "Fase|Caminho vivo")
    bool EstaDormindo() const { return bDormindo; }

    // A passagem de uma fase para a outra sem carregar mapa: o antigo Dorme e o novo Acorda, com o estado limpo.
    void Dormir();
    void Acordar();

    // O diretor que dorme à espera desta fase (a passagem antes da fase de verdade), já com o mapa à vista. Nulo se não há.
    static APDSDiretorDaFase* QuemEspera(const UObject* Contexto, int32 DaFase, bool bSoAFase);

    UFUNCTION(BlueprintPure, Category = "Fase|Caminho vivo")
    bool EstaNaCorrida() const;

    // De pé; senão, nulo.
    UFUNCTION(BlueprintPure, Category = "Fase|Caminho vivo")
    APDSInimigo* GetChefeMenor() const;

    // Fora das ondas (o puzzle errado): entram por trás do grupo, fora da tela. Não trancam a arena.
    UFUNCTION(BlueprintCallable, Category = "Fase")
    void ChamarReforco(FName Tipo, int32 Quantos);
    // Um inimigo que nasce neste lugar (a Sombra que sai do selo da Torre).
    void ChamarAqui(FName Tipo, const FVector& Onde);

    // O caminho parado num puzzle: a tela não manda seguir enquanto o portão não abre.
    UFUNCTION(BlueprintCallable, Category = "Fase")
    void FecharPassagem(bool bFechada) { bPassagemFechada = bFechada; }

    UFUNCTION(BlueprintPure, Category = "Fase")
    bool PassagemFechada() const { return bPassagemFechada; }

    // O prêmio de um puzzle: um pergaminho no chão.
    UFUNCTION(BlueprintCallable, Category = "Fase")
    void SoltarPremio(const FVector& Onde);

    // Quanto do caminho já ficou para trás neste lugar (cm).
    float NoEixo(const FVector& Lugar) const;

private:
    bool bPassagemFechada = false;

    // ── O caminho vivo ──
    bool bFaseViva = false;
    float AvancoDoGrupo = 0.f;
    float EixoDoUltimo = 0.f;
    TWeakObjectPtr<APDSInimigo> ChefeMenor;
    double HoraDaUltimaMorte = -1000.0;
    // O tipo de quem ia avisar a luta seguinte e não conseguiu.
    std::string Calado;
    bool EhDaFuga(const APDSInimigo* Inimigo) const;
    void PorNoLugar(int32 Indice, int32 Jogadores);
    // Quem vê quem, quem avisa o vizinho e quem ficou longe demais. Devolve se alguém da luta atual já viu o grupo.
    bool CuidarDosQueJaEstavamAli(const TArray<APDSLutador*>& Jogadores);
    // A barreira espera o clã entrar.
    TArray<TWeakObjectPtr<APDSBarreira>> Barreiras;
    float TempoTrancada = 0.f;
    void PorBarreiras();
    void CuidarDasBarreiras(float DeltaSeconds);
    void DerrubarPecas(EPDSQuandoCai Quando);
    // As conversas do caminho: legendas por cima da luta, sem parar nada.
    PDS::Regras::FTocadorDeCena Conversa;
    std::vector<std::string> ConversasOuvidas;
    void RodarConversa(float DeltaSeconds);

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UFUNCTION()
    void QuandoInimigoMorrer(APDSInimigo* Inimigo, AActor* Origem);

    UFUNCTION()
    void QuandoChefeCair(APDSInimigo* Chefe);

    // A câmera lenta do fim: começar em volta de um ponto, e andar o relógio dela (tempo real) a cada quadro.
    void ComecarCameraLentaDoFim(PDS::Regras::ECameraLenta Tipo, const FVector& Centro);
    void RodarCameraLenta();
    PDS::Regras::FCameraLenta CameraLenta;
    FVector CentroDaCameraLenta = FVector::ZeroVector;
    // Esta câmera lenta é quem deixou o mundo devagar (outra, da esquiva ou da finalização, pode já estar no comando).
    bool bDilatandoOMundo = false;

    // A câmera fecha no golpe final do chefe (entre ele e os monges) e no Golpe Conjunto, e volta ao grupo no fim.
    UFUNCTION()
    void QuandoGolpeConjunto(AActor* MongeA, AActor* MongeB, bool bSolo, FVector OndeFoi);
    // Fecha no par de quem está finalizando. Devolve se há o que focar (o jeito vai em JeitoDoFoco).
    bool FocarNaFinalizacao(const TArray<APDSLutador*>& Jogadores, const FRotator& Rumo, float DeltaSeconds);
    FVector FocoDaCamera = FVector::ZeroVector;
    PDS::Regras::FFocoNoPar JeitoDoFoco;
    float TempoDoFocoNoConjunto = 0.f;
    float PesoDoFoco = 0.f;

    UFUNCTION()
    void QuandoVasoQuebrar(AActor* Vaso, bool bComItem, EPDSItem Item);

    // Põe o chá ou o pergaminho no chão (os Blueprints ClasseDoCha e ClasseDoPergaminho).
    void SoltarItemNoChao(PDS::Regras::EItem Item, const FVector& Onde);

    bool LerTabelas();
    void ComecarOnda();
    // bLegendar: o chefe não leva a legenda de "passos", porque o anúncio dele já legenda a chegada.
    APDSInimigo* FazerNascer(const FString& Tipo, float NaFase, float AoLado, float MultiplicadorDeVida = 1.f,
        const PDS::Regras::FElite* Elite = nullptr, bool bLegendar = true, float Altura = 0.f,
        const FText& NomeDeChefeMenor = FText::GetEmpty());
    int32 DificuldadeEmNumero() const;
    void CuidarDosJogadores(float DeltaSeconds, const TArray<APDSLutador*>& Jogadores);
    // O fim de jogo de verdade: recordes, placar e o AoFimDeJogo (direto, ou quando a contagem do Continuar zera).
    void EncerrarJogo(const TArray<APDSLutador*>& Jogadores);
    PDS::Regras::FContinuar Continuar;
    double ContinuouEm = -1.0;          // o tempo real (GetRealTimeSeconds) do último AceitarContinuar
    // Quedas de cada jogador nesta fase, para oferecer o Modo Aprendiz (Nucleo/PDSProgresso.h).
    PDS::Regras::FOfertaDoAprendiz OfertaDoAprendiz;
    // A dica das quedas seguidas de cada jogador (bit = índice), à espera de a luta seguir: a queda que encerra o jogo
    // abre o "Continuar?", que esvazia a fila das dicas, e no solo a dica sumia sem aparecer.
    uint8 DicaDasQuedasPendente = 0;
    bool bChefeCaiuNaArena = false;     // a câmera lenta curta não vem logo depois da do chefe
    // O chefe vencido que ainda está na arena (a cena e a fuga, a rendição): não conta como "outro inimigo".
    TWeakObjectPtr<APDSInimigo> ChefeQueCaiu;
    void LentaDoUltimoDaArena();
    // bSoAArena: só as paredes da arena (o caído), sem o limite do grupo.
    void ManterNaArena(APDSLutador* Jogador, const TArray<APDSLutador*>& Jogadores, bool bSoAArena = false) const;
    // De um ponto do eixo a outro, no mesmo lado do caminho.
    void LevarNoEixo(AActor& Quem, float De, float Para, bool bVarrer = true) const;
    // O inimigo que um golpe jogou não sai da arena trancada.
    void SegurarOsJogados() const;
    // Todos os monges, a cada quadro: os vivos na arena e no grupo, o caído só na arena. E os inimigos jogados.
    void SegurarNaArena(const TArray<APDSLutador*>& Jogadores) const;
    float NoLado(const FVector& Lugar) const;
    void MoverCamera(float DeltaSeconds, const TArray<APDSLutador*>& Jogadores);
    // Vivo, ou caído sem vidas à espera de ser levantado: a câmera o enquadra e a coleira não deixa o grupo largá-lo.
    bool FicaNoQuadro(const APDSLutador* Jogador) const;
    FVector NoMundo(float Eixo, float Lado) const;
    // O giro (yaw, graus no mundo) do caminho nesse Eixo: a seta do diretor na reta.
    float RumoNoEixo(float Eixo) const;
    // A spline amostrada no espaço do diretor (X para a frente, Y para a direita, Z para cima, só o giro da seta).
    PDS::Regras::FCaminhoDaFase CaminhoDaFase;
    void LerCaminhoDoMapa();
    FTransform EspacoDoCaminho() const;
    // O chão embaixo do ponto (procurado de BuscaAcima cm acima dele para baixo, só no cenário), mais Acima. Sem chão
    // achado, o ponto mais Acima. A arena pode ficar num degrau acima ou abaixo do diretor.
    FVector NoChao(const FVector& Ponto, float Acima, float BuscaAcima) const;
    // Um lugar de nascer no eixo da fase, dentro do mapa: o que cairia antes do começo ou depois do fim entra pelo
    // outro lado da arena.
    float DentroDoMapa(float NaFase) const;
    // Onde volta quem renasce ou entra: perto dos vivos (um pouco atrás); sem ninguém de pé, onde ele mesmo caiu
    // (ou, para quem entra, onde a câmera olha).
    float EixoParaVoltar(const APDSLutador* Jogador, bool bOndeCaiu) const;
public:
    // Caiu fora do mundo (buraco, abaixo do KillZ): volta no chão perto do grupo, intocável por um instante.
    void TrazerDeVolta(APDSLutador* Jogador);
    // O fim de jogo já fechou (sem continuar aberto): ninguém entra mais na luta.
    bool JogoEncerrado() const { return bFimDeJogo && !Continuar.Aberto; }
    // O ponto que a câmera do grupo olha agora e o chão embaixo dele (para o modo foto).
    FVector GetOlharDaCamera() const;
    float GetChaoDoOlhar() const;
    // O giro (yaw) da câmera do grupo no trilho, sem a volta da câmera lenta do chefe nem o modo foto: o analógico
    // dos monges e a direita da tela do cerco seguem este, para não girar junto com a câmera de cinema. Falso sem
    // diretor com a câmera do grupo no mapa.
    static bool GiroDoTrilho(const UObject* Contexto, float& Yaw);
    // Este ponto, trazido para dentro da arena trancada, no mesmo lado do caminho. Sem diretor ou sem arena, ele mesmo.
    static FVector DentroDaArena(const UObject* Contexto, const FVector& Ponto);
private:
    void Desenhar() const;
    static int32 IndiceDoJogador(const APDSLutador* Jogador);
    // Algum outro monge de pé: o caído sem vidas só pede ajuda (legenda e dica) a quem pode levantá-lo.
    static bool TemOutroDePe(const APDSLutador* Jogador, const TArray<APDSLutador*>& Jogadores);
    void ComecarJogador(APDSLutador* Jogador, FPDSRegistroDoJogador& Registro) const;
    void ConcluirFase(const TArray<APDSLutador*>& Jogadores);

    // O que vem quando a fila de cenas acaba.
    enum class EDepoisDaHistoria : uint8 { Nada, ComecarOnda, Resultado };
    bool LerHistoria();
    // Põe na fila as cenas do momento; devolve false se não há nenhuma (e então nada espera).
    bool TocarMomento(PDS::Regras::EMomentoDaCena Momento, EDepoisDaHistoria Depois);
    void TocarProximaCena();
    void RodarHistoria(float DeltaSeconds, const TArray<APDSLutador*>& Jogadores);
    void AcabarHistoria();
    void SoltarOnda();
    void EsperarProximaFase();
    // A fase vencida acabou de vez (resultado e santuário fechados): a luta fica parada até a próxima abrir.
    void SairDaFase();
    void AbrirResultado();
    void FecharResultado();

    void RodarSobrevivencia(float DeltaSeconds, int32 InimigosVivos, int32 Monges);
    void FazerEntrarDaFila(int32 InimigosVivos);
    void PorChaNoMeio();
    int64 PontosDoGrupo(const TArray<APDSLutador*>& Jogadores) const;

    UFUNCTION()
    void QuandoChefeMudarEtapa(EPDSEtapaDoChefe Etapa);
    void AbrirProximaFase();

    FText NomeDaFase;
    float Comprimento = 0.f;
    std::vector<PDS::Regras::FOnda> Ondas;
    PDS::Regras::FEstadoDaFase Estado;
    TMap<TWeakObjectPtr<APDSLutador>, FPDSRegistroDoJogador> Registros;
    int32 JogadoresNaOnda = 1;
    // Para quantos monges os chefes vivos nasceram: quem entra depois os faz crescer (CrescerChefesComOGrupo).
    int32 JogadoresDosChefes = 1;
    void CrescerChefesComOGrupo(int32 Jogadores);
    bool bFimDeJogo = false;
    bool bTabelasOk = false;
    FTimerHandle TimerDaProximaFase;
    PDS::Regras::FEnquadramento Enquadramento;
    // Os APDSTrechoDaCamera do mapa, no eixo da fase (lidos no BeginPlay).
    std::vector<PDS::Regras::FTrechoDaCamera> TrechosDaCamera;
    void LerTrechosDaCamera();
    bool bCameraPronta = false;
    bool bDormindo = false;
    bool bJaPassou = false;         // a fase dele acabou: não acorda de novo
    void PassarPara(APDSDiretorDaFase& Novo);
    void CarregarLugarSeguinte();
    // Vencida a primeira luta desta fase, o que ficou para trás sai da memória (o cenário da fase vencida e a passagem).
    void LimparOQuePassou();
    bool bLimpouOQuePassou = false;
    // A lua, o céu, a névoa, a imagem e os sons soltos do mapa deste diretor: só um mapa por vez os tem ligados.
    void LigarAmbiente(bool bLigado) const;
    UPROPERTY(Transient)
    TObjectPtr<ULevelStreamingDynamic> LugarCarregando;
    double ComecouAEsperarOLugar = -1.0;
    // O que o BeginPlay fazia: ler as tabelas e o caminho e passar a ouvir a luta.
    void Comecar();
    // Quanto a câmera está perto e por trás (1 andando, 0 na arena).
    float PesoDoPasseio = 1.f;
    float FaltaDoPasseio = 0.f;     // s até ela voltar a chegar perto, depois da luta
    // A altura do chão do grupo (a média dos pés de quem está no chão, suavizada): o olhar da câmera sobe e desce com
    // a fase. Antes de alguém pisar, a altura do diretor.
    float ChaoDoGrupo = 0.f;
    bool bChaoDoGrupoPronto = false;
    // Antes de alguém pisar: a altura do caminho onde a câmera olha (a do diretor, na reta).
    float GetChaoDoGrupo() const { return bChaoDoGrupoPronto ? ChaoDoGrupo : static_cast<float>(NoMundo(Enquadramento.Eixo, 0.f).Z); }
    float TempoNaFase = 0.f;
    float TempoDeLuta = 0.f;        // o relógio das medalhas
    bool bRelogioParado = false;    // parou na vitória
    bool bTemTempoDaFase = false;   // há medalha para mostrar no resultado
    EPDSMedalha MedalhaDaFase = EPDSMedalha::Nenhuma;
    bool bRecordeDeTempo = false;
    bool bAvisouComeco = false;     // a primeira dica da fase já foi pedida
    bool bAlguemCercado = false;    // no quadro anterior (a dica do cerco sai quando ele começa)
    bool bDoisDeChiCheio = false;   // no quadro anterior (a do Golpe Conjunto sai quando o segundo enche)
    bool bLutaParadaAntes = false;  // no quadro anterior: quando a luta para, a dica da tela some
    bool bSaindoDaFase = false;     // o resultado e o santuário fecharam: a luta fica parada até a próxima fase

    std::vector<PDS::Regras::FCenaDaHistoria> CenasDaHistoria;
    std::vector<PDS::Regras::FFala> Falas;
    std::vector<PDS::Regras::FQuemFala> TabelaDeQuemFala;
    std::vector<std::string> FilaDeCenas;
    PDS::Regras::FTocadorDeCena Tocador;
    bool bNaHistoria = false;
    bool bHistoriaParaALuta = false;    // a da transformação só põe legendas: a luta segue
    bool bComecoTocado = false;
    bool bTransformacaoTocada = false;
    EDepoisDaHistoria DepoisDaHistoria = EDepoisDaHistoria::Nada;

    std::vector<PDS::Regras::FDestaque> Destaques;
    PDS::Regras::FTelaDeResultado TelaDeResultado;
    bool bNoResultado = false;
    PDS::Regras::FTelaDeResultado TelaDoSantuario;
    bool bNoSantuario = false;
    bool AbrirSantuario();
    void FecharSantuario();

    std::vector<PDS::Regras::FTipoDaSobrevivencia> TiposDaSobrevivencia;
    PDS::Regras::FSobrevivencia EstadoDaSobrevivencia;
    PDS::Regras::FOndaDaSobrevivencia OndaDaSobrevivencia;
    std::vector<PDS::Regras::FElite> Elites;     // Data/Elites.csv (vazio: ninguém vira elite)
    int32 ElitesNaOnda = 0;                     // Sobrevivência: quantas já entraram nesta onda
    // O desafio do dia (cópia do efeito da instância, lida no BeginPlay).
    PDS::Regras::FEfeitoDoDia EfeitoDoDia;
    bool bComEfeitoDoDia = false;
    bool bDesafioDosQuatro = false;
    PDS::Regras::FDesafioDosQuatro EstadoDosQuatro;
    void RodarDesafioDosQuatro(float DeltaSeconds, int32 InimigosVivos, const TArray<APDSLutador*>& Jogadores);
    float LadoDaEntrada = 1.f;
};
