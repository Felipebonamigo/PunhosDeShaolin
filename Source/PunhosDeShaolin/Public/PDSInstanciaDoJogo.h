// PUNHOS DE SHAOLIN — a instância do jogo: o que vive enquanto o jogo está aberto, de um mapa para o outro.
//
// Guarda o progresso (no PC, Saved/SaveGames/Progresso.sav: texto "chave=valor" lido pelo núcleo em
// Nucleo/PDSProgresso.h), a dificuldade escolhida, os monges escolhidos e o que cada jogador leva de uma fase para a
// outra. É ela que abre os mapas: menu → fase 1 → fase 2 … → vitória, sempre pelo nome na coluna Mapa de
// Data/Fases.csv.
//
// As telas (WBP_Menu, WBP_Selecao, WBP_Opcoes) só chamam as funções daqui: nenhuma regra mora no Blueprint.
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Containers/Ticker.h"
#include "InputCoreTypes.h"
#include "PDSCarregamento.h"
#include "PDSDesempenho.h"
#include "PDSDesenhosDeBotao.h"
#include "PDSGravacao.h"
#include "PDSBrasa.h"
#include "PDSHabilidades.h"
#include "PDSCreditos.h"
#include "PDSEscolherFase.h"
#include "PDSEstatisticas.h"
#include "PDSProgresso.h"
#include "PDSTrajes.h"
#include "PDSTipos.h"
#include "PDSInstanciaDoJogo.generated.h"

class FUniqueNetId;
class IInputProcessor;
struct FAnalogInputEvent;
struct FKeyEvent;

class APDSLutador;
class UNiagaraComponent;
class USoundClass;
class USoundMix;
class UUserWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarEscolha);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoSairDaEscolha);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarTeclas);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarOpcoes);
// O jogador trocou de aparelho (do teclado para o controle, ou de controle): as dicas e as opções redesenham os botões.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoMudarFamiliaDeBotoes, int32, Jogador, EPDSFamiliaDeBotoes, Familia);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoEntrarNoPlacar, EPDSModoDoPlacar, Modo, int32, Posicao);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPDSAoMudarIniciais);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoMudarBestiario, FName, Id, EPDSEstadoDaFicha, Estado);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoAcharReliquia, FName, Id, FText, Nome);
// Uma conquista nova (o aviso no canto da tela escuta este).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoGanharConquista, FName, Id, FText, Nome);
// A dica que ensina jogando: o texto traz marcas de botão ({soco}, {agarrar}...) que a interface troca pelo desenho.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoMostrarDica, FName, Id, FText, Texto, float, Duracao, int32, Jogador);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoEsconderDica, FName, Id);

UCLASS()
class PUNHOSDESHAOLIN_API UPDSInstanciaDoJogo : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Init() override;
    virtual void Shutdown() override;

    // A instância do jogo, se for esta classe. O DefaultEngine.ini a põe também no Play do editor; nula só se alguém
    // trocar a GameInstanceClass (ou num teste que monta o mundo sem ela).
    static UPDSInstanciaDoJogo* Obter(const UObject* Contexto);
    // Dificuldade da partida (a do salvo); Normal se não há instância.
    static EPDSDificuldade DificuldadeAtual(const UObject* Contexto);

    // ── Ajustes (no Blueprint filho, BP_InstanciaDoJogo) ────────────────────────────────
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo")
    FName MapaDoMenu = TEXT("L_Menu");

    // O lutador de onde saem as teclas padrão (os mapas de controle dele), lidas já no Init: a tela de opções do
    // menu principal mostra e troca as teclas certas antes da primeira luta.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Controles")
    TSubclassOf<APDSLutador> LutadorDasTeclasPadrao;

    // Volume das opções: o mix é empurrado uma vez e cada classe de som ganha o volume guardado.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Som")
    TObjectPtr<USoundMix> MixDasOpcoes;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Som")
    TObjectPtr<USoundClass> ClasseDaMusica;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Som")
    TObjectPtr<USoundClass> ClasseDosEfeitos;

    // ── Menu principal ──────────────────────────────────────────────────────────────────
    // Na ordem da tela: Continuar, Novo jogo, Escolher fase, Sala de Treino, Sobrevivência, Desafio do dia, Desafio
    // dos Quatro, Conquistas, Bestiário, Trajes, Placar, Estatísticas, Opções, Créditos, Sair (só no PC). "Continuar"
    // só com uma volta em andamento além da fase 1 (vencida a história, a volta acaba e ele some); "Escolher fase"
    // depois de alcançar a fase 2; o Desafio dos Quatro depois de vencer a história.
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    TArray<EPDSItemDoMenu> GetItensDoMenu() const;

    // O texto do botão ("Desafio dos Quatro").
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    static FText GetNomeDoItemDoMenu(EPDSItemDoMenu Item);

    // Começa do zero na fase 1. A história recomeça: zera os finalizados, os poupados, a experiência e as melhorias.
    // O resto do progresso continua ("Continuar" ainda leva aonde chegou).
    // Com bCaminhoDoMestre (só depois de vencer a história; ver CaminhoDoMestreLiberado), guarda as melhorias e a
    // experiência e deixa os inimigos mais duros (Nucleo/PDSCaminhoDoMestre.h).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void NovoJogo(EPDSDificuldade Nivel, bool bCaminhoDoMestre = false);

    // O menu mostra a opção "Caminho do Mestre" no Novo jogo.
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    bool CaminhoDoMestreLiberado() const;

    // A volta salva é o Caminho do Mestre (o "Continuar" e a tela mostram a marca).
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    bool EstaNoCaminhoDoMestre() const { return Progresso.CaminhoDoMestre; }

    // O Caminho do Mestre vale nesta fase? Só nas fases da história, fora da fase avulsa e dos desafios. O diretor,
    // o inimigo e o combate perguntam; o selo do HUD usa este, não o EstaNoCaminhoDoMestre (que é da volta salva).
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu", meta = (WorldContext = "Contexto"))
    static bool MestreNestaFase(const UObject* Contexto);

    // Começa da fase mais adiantada já alcançada, com a dificuldade guardada.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void Continuar();

    // ── Escolher fase (Nucleo/PDSEscolherFase.h) ─────────────────────────────────────────
    // Rejogar uma fase da história já liberada, sem mexer na história (vale o tempo e a medalha). Depois vem a
    // escolha dos monges, como no Continuar. Falso se a fase não está liberada.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolher fase")
    bool EscolherFase(int32 Fase);

    // Lê Data/Fases.csv do disco: chamar uma vez ao abrir a tela e guardar (por isso não é Pure).
    UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "Jogo|Escolher fase")
    TArray<FPDSFaseParaEscolher> GetFasesParaEscolher() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolher fase")
    bool EhFaseAvulsa() const { return bFaseAvulsa; }

    // O prólogo (roteiro 0.1 e 0.2) toca uma vez, no começo da fase 1 de um Novo jogo. Devolve se ainda devia tocar
    // e o dá por tocado.
    bool ConsumirPrologo();

    // Só no PC; nos consoles não faz nada (o menu nem mostra).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void Sair();

    // PC (falso nos consoles, ou com -SimularConsole): o WBP_Opcoes esconde tela cheia e qualidade, e as dicas de
    // teclado e o teclado dividido só aparecem no PC.
    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    static bool EhPC();
    // Há teclado para jogar (só no PC): a distribuição dos controles e a conta deles dependem disto.
    static bool TemTecladoParaJogar();

    // Confirmar dos menus fica à direita (a tecla de confirmar da plataforma é o botão da direita, como na Nintendo).
    // No PC, -ConfirmarADireita na linha de comando força, para testar o caminho do Switch 2 sem o kit.
    static bool ConfirmarADireitaNaPlataforma();

    // O perfil de desempenho da plataforma (Nucleo/PDSDesempenho.h): portátil no Switch 2, completo no resto. No PC,
    // -Perfil=portatil na linha de comando simula o do Switch 2. Escolhido uma vez, na primeira pergunta.
    static PDS::Regras::EPerfilDeDesempenho PerfilDeDesempenho();
    static const PDS::Regras::FLimitesDeEfeitos& LimitesDeEfeitos();

    // Para os efeitos (Niagara: o parâmetro de usuário "EscalaDeEfeitos" multiplica a quantidade de partículas).
    UFUNCTION(BlueprintPure, Category = "Jogo|Desempenho")
    static float GetEscalaDeEfeitos();

    // Passa a escala do perfil ao efeito recém-criado (o parâmetro de usuário "EscalaDeEfeitos" do Niagara) e o
    // devolve. Todo efeito criado em C++ passa por aqui; nos Blueprints, ler GetEscalaDeEfeitos ao criar.
    static UNiagaraComponent* EscalarEfeito(UNiagaraComponent* Efeito);
    std::vector<bool> JogadoresComControle() const;
    PDS::Regras::FDistribuicao Distribuir(int32 Jogadores, PDS::Regras::EArranjoDosControles Com) const;

    // O aviso de "salvando" no canto da tela (WBP_AvisoDeSalvar): fica enquanto grava e no mínimo 1,5 s.
    UFUNCTION(BlueprintPure, Category = "Jogo|Progresso")
    bool MostrandoAvisoDeSalvando() const;

    // A gravação falhou 3 vezes seguidas: o aviso troca para "não foi possível salvar" por 5 s.
    UFUNCTION(BlueprintPure, Category = "Jogo|Progresso")
    bool MostrandoErroAoSalvar() const;

    // O salvo existe, mas a plataforma não o entregou ao abrir: o jogo roda com o padrão e não grava nada por cima
    // nesta vez (o progresso pode estar lá, inteiro). O menu principal avisa: "Não foi possível ler o progresso
    // salvo. Nada será gravado até o jogo ser aberto de novo."
    UFUNCTION(BlueprintPure, Category = "Jogo|Progresso")
    bool SalvoNaoFoiLido() const;

    // O salvo (e a reserva) vieram estragados: o jogo começou do padrão e guardou uma cópia. O menu avisa uma vez:
    // "O progresso salvo estava danificado e o jogo começou do início."
    UFUNCTION(BlueprintPure, Category = "Jogo|Progresso")
    bool SalvoEstavaEstragado() const;

    // O menu chama ao mostrar o aviso do estragado: a próxima volta ao menu não o mostra de novo.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Progresso")
    void AvisoDeEstragadoVisto();

    // Apaga fase alcançada, recorde e estatísticas; as opções ficam.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Menu")
    void ApagarProgresso();

    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    int32 GetFaseAlcancada() const { return Progresso.FaseAlcancada; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    int64 GetRecorde() const { return Progresso.Recorde; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Menu")
    EPDSDificuldade GetDificuldade() const;

    // ── Escolha dos monges (WBP_Selecao) ────────────────────────────────────────────────
    // Até 4 jogadores. Jogador: 0 a 3 (o 0 está sempre dentro). Passo: +1 ou -1 (dá a volta).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void MudarMonge(int32 Jogador, int32 Passo);

    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void ConfirmarMonge(int32 Jogador);

    // Entra com o próprio botão, já num monge diferente do anterior. Falso se não há controle para ele.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool EntrarJogador(int32 Jogador);

    // Voltar de um jogador: desfaz a confirmação dele, senão ele sai. Falso só para o jogador 0 sem nada a desfazer
    // (a tela volta ao menu).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool VoltarNaEscolha(int32 Jogador);

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool EscolhaPronta() const;

    // Com a escolha pronta, abre a fase de onde o jogo começa (Novo jogo: 1; Continuar: a da volta; Escolher fase:
    // a escolhida) ou a arena que abriu a escolha (EscolherParaArena; a Sala de Treino também). Conta a partida (a
    // sala não conta; o "de novo" e o Recomeçar não passam por aqui).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool ComecarLuta();

    // Abre a escolha dos monges para uma arena (o item do menu chama isto e abre o WBP_Selecao): o ComecarLuta abre
    // a Sobrevivência, o desafio do dia (com os modificadores do dia em que a escolha abriu), o Desafio dos Quatro
    // ou a Sala de Treino. Falso se a arena não está liberada (o dos Quatro antes de vencer a história; o do dia sem
    // a tabela): o item fica no menu e não faz nada.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool EscolherParaArena(EPDSArena Arena);

    // A arena que a escolha aberta vai abrir (Nenhuma: a história).
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    EPDSArena GetArenaDaEscolha() const { return ArenaDaEscolha; }

    // A tela da escolha está aberta (a câmera do menu chega perto dos monges).
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool EscolhaAberta() const { return bEscolhaAberta; }

    // Id do monge do jogador ("long", "shen"); vazio para quem não entrou.
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    FName GetMonge(int32 Jogador) const;

    // Nome e título do lutador em Data/Lutadores.csv, para a tela da escolha (vazios se o id não existe).
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    FText GetNomeDoLutador(FName IdDoLutador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    FText GetTituloDoLutador(FName IdDoLutador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool JogadorConfirmou(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool JogadorEntrou(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    int32 GetJogadoresNaEscolha() const;

    // Modo Aprendiz do jogador (0 a 3): apanha menos, mais chi, mais folga na esquiva (Nucleo/PDSAcessibilidade.h).
    // Só muda antes de confirmar.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void AlternarAprendiz(int32 Jogador);

    // Na luta, pela pausa: liga ou desliga o Aprendiz de quem entrou (0 a 3). Devolve como ficou.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    bool AlternarAprendizNaLuta(int32 Jogador);

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    bool EhAprendiz(int32 Jogador) const;

    // Traje do jogador (0 a 3): passa só pelos liberados do monge dele, antes de confirmar (Data/Trajes.csv).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Escolha")
    void MudarTraje(int32 Jogador, int32 Passo);

    // Id do traje ("longDragao"); vazio para quem não entrou. O lutador veste no começo da fase.
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    FName GetTrajeDoJogador(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    FText GetNomeDoTrajeDoJogador(int32 Jogador) const;

    // Todos os trajes do monge, em ordem, para a galeria e para as setas da escolha.
    UFUNCTION(BlueprintPure, Category = "Jogo|Escolha")
    TArray<FPDSTraje> GetTrajesDoMonge(FName Monge) const;

    // Entrar no meio da fase (Start no controle, ou o soco do WASD no teclado dividido): entra e já confirma.
    // bNoControleDoUm: é quem pegou o controle 0 com o jogador 0 sozinho no teclado (PodeEntrarNoControleDoUm).
    bool EntrarNaLuta(int32 Jogador, bool bNoControleDoUm = false);

    // O jogador 0 está sozinho na partida, jogando no teclado, e há controle conectado (só no PC): o Start do
    // controle 0, que chega a ele, é de quem chegou e pegou o controle. Esse entra como jogador 1 no controle 0, e o
    // teclado fica sozinho com o 0 até a partida acabar ou o 1 sair (regra do núcleo: ArranjoDosControles).
    bool PodeEntrarNoControleDoUm() const;

    // A tela da escolha ouve cada aparelho por aqui (o menu não tem um jogador da Unreal para cada controle): o
    // ouvido das teclas chama antes da interface e do jogo. Verdadeiro: a tecla foi usada (a interface não a vê).
    bool OuviuTecla(const FKeyEvent& Evento);
    void SoltouTecla(const FKeyEvent& Evento);
    bool OuviuEixo(const FAnalogInputEvent& Evento);
    // Um clique do mouse conta como o jogador 0 no teclado.
    void OuviuClique();

    // Quem caiu (o aparelho desconectado) na luta: o jogador que joga com aquele controle, pela distribuição; -1 se
    // não se sabe (no console, quem pergunta usa o usuário do controle de cada jogador).
    int32 GetJogadorDoAparelhoQueCaiu(FPlatformUserId Usuario) const;

    // ── Controles ───────────────────────────────────────────────────────────────────────
    // Conta os controles conectados e reparte (regra do núcleo, DistribuirControles e ArranjoDosControles): com o 0
    // sozinho, o controle 0 é dele (sem controle, o teclado se divide); quem pega o controle 0 com ele no teclado
    // entra no controle 0, e os controles passam a ir a partir do 1. Com dois ou mais dentro, o arranjo não muda até
    // a partida acabar. Chamado ao abrir cada fase e quando alguém entra ou sai.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Controles")
    void AplicarControles();

    // O jogador tem com o que jogar com os controles conectados agora.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    bool PodeJogar(int32 Jogador) const;

    // Sem controle conectado: o jogador 0 nas setas, o WASD é do 1 (que entra com o J).
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    bool TecladoDividido() const { return bTecladoDividido; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    int32 GetControlesConectados() const;

    UPROPERTY(BlueprintAssignable, Category = "Jogo|Escolha")
    FPDSAoMudarEscolha AoMudarEscolha;

    // O jogador 0 voltou na escolha sem nada a desfazer: a tela volta ao menu.
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Escolha")
    FPDSAoSairDaEscolha AoSairDaEscolha;

    // ── Fases ───────────────────────────────────────────────────────────────────────────
    // Abre o mapa da fase (coluna Mapa de Data/Fases.csv). Falso se a fase ou o mapa não existem na tabela.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    bool AbrirFase(int32 Fase);

    // A próxima fase já está no mundo: passa a valer (progresso, o que cada um leva), sem abrir mapa.
    bool EntrarNaProximaFase();

    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    void IrParaMenu();

    // O diretor avisa: fase vencida. Guarda o progresso e o que cada jogador leva. Verdadeiro se era a última.
    bool RegistrarFaseConcluida(int32 Fase, const TArray<APDSLutador*>& Jogadores, const TArray<int32>& Vidas, bool bContinuou = false);

    // Depois da tela de "fase concluída": a próxima fase ou, depois da última, o menu com a vitória.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    void IrParaProximaFase();

    // A fase que a história abre depois desta (0 se nenhuma: última, avulsa, arena).
    UFUNCTION(BlueprintPure, Category = "Jogo|Fases")
    int32 GetProximaFase() const { return ProximaFase; }

    // O diretor avisa: todos sem vidas. Guarda o recorde. Verdadeiro se é recorde novo.
    bool RegistrarFimDeJogo(int64 Pontos);

    // ── Desafios de combo da sala de treino (Nucleo/PDSDesafios.h) ──────────────────────
    // Marca o desafio como feito e grava; verdadeiro se é a primeira vez.
    bool MarcarDesafioFeito(FName Id);
    const PDS::Regras::FDesafiosFeitos& GetDesafiosFeitos() const { return Progresso.Desafios; }

    // ── Tempo e medalhas por fase (Data/Medalhas.csv; regras em Nucleo/PDSMedalhas.h) ─────
    // O diretor avisa o tempo de luta da fase vencida. Guarda o recorde da fase e devolve a medalha; bRecorde é
    // verdadeiro se bateu um melhor tempo de antes (na primeira vitória da fase, falso: não havia o que bater).
    EPDSMedalha RegistrarTempoDaFase(int32 Fase, float Tempo, int64 Pontos, bool& bRecorde);

    // 0 se a fase nunca foi vencida.
    UFUNCTION(BlueprintPure, Category = "Jogo|Medalhas")
    float GetMelhorTempoDaFase(int32 Fase) const;

    // O tempo em segundos como relógio de recorde ("4:07.25"), igual ao da tela de estatísticas: o HUD, o resultado
    // e o WBP_EscolherFase usam este (0 vira "0:00.00"; quem mostra decide pôr "—" na fase nunca vencida).
    UFUNCTION(BlueprintPure, Category = "Jogo|Medalhas")
    static FText GetTextoDoRelogio(float Segundos);

    UFUNCTION(BlueprintPure, Category = "Jogo|Medalhas")
    int64 GetMelhoresPontosDaFase(int32 Fase) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Medalhas")
    EPDSMedalha GetMedalhaDaFase(int32 Fase) const;

    // O tempo máximo (s) para a medalha nesta fase; 0 se a fase não tem meta (treino, Sobrevivência).
    UFUNCTION(BlueprintPure, Category = "Jogo|Medalhas")
    float GetMetaDaMedalha(int32 Fase, EPDSMedalha Medalha) const;

    // A medalha que este tempo daria agora (o relógio do HUD muda de cor quando passa de uma meta).
    UFUNCTION(BlueprintPure, Category = "Jogo|Medalhas")
    EPDSMedalha GetMedalhaDoTempo(int32 Fase, float Tempo) const;

    // ── Sobrevivência (Nucleo/PDSSobrevivencia.h) ───────────────────────────────────────
    // Abre a arena da Sobrevivência (a linha FaseDaSobrevivencia de Data/Fases.csv). Não mexe na história. O menu
    // entra pela escolha (EscolherParaArena); o ComecarLuta chama isto e conta a partida.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Sobrevivência")
    bool AbrirSobrevivencia();

    // Abre a Sala de Treino (linha 0 de Data/Fases.csv), com a escolha dos monges já feita. Não mexe na história. O
    // menu entra pela escolha: EscolherParaArena(SalaDeTreino) e o ComecarLuta do WBP_Selecao chama isto.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Treino")
    bool AbrirSalaDeTreino();

    // ── Desafio do dia (Data/Modificadores.csv; regras em Nucleo/PDSDesafioDoDia.h) ─────
    // A arena da Sobrevivência com os dois modificadores de hoje (a data do PC). O recorde é só do dia.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Desafio do dia")
    bool AbrirDesafioDoDia();

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio do dia")
    bool EhDesafioDoDia() const { return bDesafioDoDia; }

    // ── Desafio dos Quatro (Nucleo/PDSDesafioDosQuatro.h) ────────────────────────────────
    // Os quatro chefes em sequência na arena da Sobrevivência; liberado depois de vencer a história.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Desafio dos Quatro")
    bool AbrirDesafioDosQuatro();

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio dos Quatro")
    bool EhDesafioDosQuatro() const { return bDesafioDosQuatro; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio dos Quatro")
    bool DesafioDosQuatroLiberado() const;

    // Segundos (0 = nunca venceu).
    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio dos Quatro")
    float GetMelhorTempoDosQuatro() const { return static_cast<float>(Progresso.Quatro.MelhorTempo) / 1000.f; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio dos Quatro")
    int64 GetVitoriasNosQuatro() const { return Progresso.Quatro.Vitorias; }

    // Mais chefes vencidos numa partida (0 a 4), para "chegou ao Gigante" antes da primeira vitória.
    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio dos Quatro")
    int32 GetMaisLongeNosQuatro() const { return Progresso.Quatro.MaisLonge; }

    // O diretor chama no fim (vencendo ou sem vidas). Devolve verdadeiro se bateu o melhor tempo de antes (a primeira
    // vitória não é "melhor tempo!").
    bool RegistrarDesafioDosQuatro(bool bVitoria, int32 Chefes, float Tempo);

    // O id do chefe N (1 a 4) do desafio, na ordem; None fora disso. Para o menu ("chegou ao Gigante": o chefe
    // GetMaisLongeNosQuatro + 1) e o fim ("caiu no 3º": o chefe Chefes + 1), com GetNomeDoLutador.
    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio dos Quatro")
    FName GetChefeDoDesafio(int32 Numero) const;

    // Os de hoje (a tela do menu mostra antes de entrar). Com a escolha aberta para o desafio do dia, os do dia em
    // que ela abriu; na partida, os que ela está jogando (mesmo depois da meia-noite).
    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio do dia")
    TArray<FPDSModificador> GetModificadoresDeHoje() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio do dia")
    int64 GetRecordeDeHojeEmOndas() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio do dia")
    int64 GetRecordeDeHojeEmPontos() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Desafio do dia")
    int64 GetDiasDeDesafio() const { return Progresso.DesafioDoDia.DiasJogados; }

    // ── Estatísticas (Nucleo/PDSEstatisticas.h) ──────────────────────────────────────────
    // As linhas da tela do menu, na ordem, agrupadas (Jornada, Combate, Coleção, Arenas).
    UFUNCTION(BlueprintPure, Category = "Jogo|Estatísticas")
    TArray<FPDSLinhaDeEstatistica> GetEstatisticas() const;

    // ── Créditos (Data/Creditos.csv e Data/CreditosDeTerceiros.csv; Nucleo/PDSCreditos.h) ─
    // A lista na ordem de subir. A tela (depois do final e no menu) chama ComecarCreditos ao abrir, põe os itens um
    // embaixo do outro, cada um com a sua Altura, e a cada quadro põe o topo da lista em Y = GetPosicaoDosCreditos
    // (começa logo abaixo da tela e sobe), com a mesma AlturaDaTela passada a AvancarCreditos.
    UFUNCTION(BlueprintPure, Category = "Jogo|Créditos")
    TArray<FPDSItemDosCreditos> GetCreditos() const;

    UFUNCTION(BlueprintCallable, Category = "Jogo|Créditos")
    void ComecarCreditos();

    // A tela chama a cada quadro; segurar um botão acelera. Devolve verdadeiro no quadro em que a lista acaba.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Créditos")
    bool AvancarCreditos(float Dt, bool bSegurando, float AlturaDaTela = 1080.f);

    // Algum jogador segura o confirmar (o mesmo da escolha: o da plataforma no controle, Enter/espaço, J): o bSegurando
    // do AvancarCreditos. O menu só tem o jogador 1 na Unreal; isto ouve todos os aparelhos. Começa solto a cada
    // ComecarCreditos (o confirmar que abriu os créditos não acelera até ser apertado de novo).
    UFUNCTION(BlueprintPure, Category = "Jogo|Créditos")
    bool AlguemSegurandoConfirmar() const { return ConfirmarSegurados.Num() > 0; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Créditos")
    float GetSubidaDosCreditos() const { return RolagemDosCreditos.Subiu; }

    // Y do topo da lista na tela: AlturaDaTela − subida.
    UFUNCTION(BlueprintPure, Category = "Jogo|Créditos")
    float GetPosicaoDosCreditos(float AlturaDaTela = 1080.f) const;

    // ── Bestiário (Data/Bestiario.csv; regras em Nucleo/PDSBestiario.h) ──────────────────
    // O diretor (inimigo comum) e o subsistema da luta (chefe que cai ou foge) anotam cada derrota.
    void AnotarNoBestiario(FName IdDoLutador);

    // As fichas na ordem da tabela, para a tela do bestiário (menu, Extras).
    UFUNCTION(BlueprintPure, Category = "Jogo|Bestiário")
    TArray<FPDSFichaDoBestiario> GetBestiario() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Bestiário")
    int32 GetFichasReveladas() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Bestiário")
    int32 GetTotalDeFichas() const { return static_cast<int32>(TabelaDoBestiario.size()); }

    // Ficha nova (Revelada) ou dica nova (ComDica): o HUD avisa "novo no bestiário" com o nome.
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Bestiário")
    FPDSAoMudarBestiario AoMudarBestiario;

    // ── Relíquias escondidas (Data/Reliquias.csv; regras em Nucleo/PDSReliquias.h) ───────────
    // O APDSReliquia guarda ao ser achada. Verdadeiro se é nova (grava na hora: é rara e o jogador não pode perdê-la).
    bool GuardarReliquiaAchada(FName Id);

    // O Id está em Data/Reliquias.csv? (O APDSReliquia confere no BeginPlay e avisa o erro de montagem.)
    UFUNCTION(BlueprintPure, Category = "Jogo|Relíquias")
    bool ReliquiaExiste(FName Id) const { return ReliquiaDoId(Id) != nullptr; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Relíquias")
    bool TemReliquiaAchada(FName Id) const;

    // Todas na ordem da tabela, para a aba "Relíquias" do bestiário.
    UFUNCTION(BlueprintPure, Category = "Jogo|Relíquias")
    TArray<FPDSFichaDaReliquia> GetReliquias() const;

    // Achadas e o total, numa fase (ou em todas com 0): "1 de 2" no resultado da fase, "5 de 8" no bestiário.
    UFUNCTION(BlueprintPure, Category = "Jogo|Relíquias")
    int32 GetReliquiasAchadas(int32 Fase = 0) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Relíquias")
    int32 GetTotalDeReliquias(int32 Fase = 0) const;

    // Relíquia nova: o HUD avisa "relíquia encontrada" com o nome.
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Relíquias")
    FPDSAoAcharReliquia AoAcharReliquia;

    // O efeito somado de hoje, para o diretor; nulo fora do desafio do dia.
    const PDS::Regras::FEfeitoDoDia* GetEfeitoDoDia() const { return bDesafioDoDia ? &EfeitoDoDia : nullptr; }

    // O diretor avisa: a partida acabou. Guarda o recorde; verdadeiro se bateu o de ondas ou o de pontos.
    bool RegistrarSobrevivencia(int32 Vencidas, int64 Pontos);

    UFUNCTION(BlueprintPure, Category = "Jogo|Sobrevivência")
    int32 GetRecordeDeOndas() const { return static_cast<int32>(Progresso.Sobrevivencia.Onda); }

    UFUNCTION(BlueprintPure, Category = "Jogo|Sobrevivência")
    int64 GetRecordeDePontosNaSobrevivencia() const { return Progresso.Sobrevivencia.Pontos; }

    // O que o jogador trouxe da fase anterior (vidas, chi, vida, pontos). Falso se começa do zero.
    bool PegarJogadorSalvo(int32 Jogador, PDS::Regras::FJogadorSalvo& Saida) const;

    // Um inimigo caiu: conta nas estatísticas (e nas conquistas) em todo modo. Na história (bNaHistoria), também
    // para o final: ficou tonto e foi finalizado, ou ficou tonto e caiu de outro jeito (poupado).
    void ContarInimigo(bool bFinalizado, bool bFicouTonto, bool bNaHistoria);

    // ── O caminho do monge: os dois finais e a experiência (Nucleo/PDSCaminho.h) ─────────
    // Qual final a cena 4.5 mostra. O placar fica escondido do jogador.
    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    EPDSFinal GetFinalDaHistoria() const;

    // Experiência ainda não gasta (do grupo) e quanto entrou na última fase concluída.
    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    int64 GetExperiencia() const { return Progresso.Caminho.Experiencia; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    int64 GetExperienciaDaUltimaFase() const { return ExperienciaDaUltimaFase; }

    // As melhorias de Data/Melhorias.csv, na ordem da tabela (para a tela do santuário entre as fases).
    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    TArray<FName> GetMelhorias() const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    FText GetNomeDaMelhoria(FName Melhoria) const;

    // "+15 de vida": o que um nível dá.
    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    FText GetDescricaoDaMelhoria(FName Melhoria) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    int32 GetNivelDaMelhoria(FName Monge, FName Melhoria) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    int32 GetNiveisDaMelhoria(FName Melhoria) const;

    // Custo do próximo nível; -1 no máximo.
    UFUNCTION(BlueprintPure, Category = "Jogo|Caminho")
    int32 GetCustoDaMelhoria(FName Monge, FName Melhoria) const;

    // Gasta a experiência e grava. Falso se não deu.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Caminho")
    bool ComprarMelhoria(FName Monge, FName Melhoria);

    // O que as melhorias compradas dão a um monge (o diretor aplica ao nascer).
    PDS::Regras::FBonusDoMonge BonusDoMonge(FName Monge) const;

    // ── A árvore de habilidades (Nucleo/PDSHabilidades.h): no santuário, cada jogador escolhe uma de duas ──────
    // Jogador conta de 0, como no resto desta classe. As opções dele num santuário (1 a 3), na ordem da tabela.
    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    TArray<FName> GetHabilidadesDoSantuario(int32 Jogador, int32 Santuario) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    FText GetNomeDaHabilidade(FName Habilidade) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    FText GetDescricaoDaHabilidade(FName Habilidade) const;

    // brasa, punhos, montanha ou vento: a coluna e a cor na tela.
    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    FName GetLadoDaHabilidade(FName Habilidade) const;

    // Vazio se ainda não escolheu.
    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    FName GetHabilidadeEscolhida(int32 Jogador, int32 Santuario) const;

    // Quantos santuários já abriram: no santuário depois da fase N, N; durante a fase N, N - 1.
    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    int32 GetSantuariosAbertos() const;

    // Escolhe (ou troca) e grava. Falso se a habilidade é de outro monge ou de um santuário que não abriu.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Habilidades")
    bool EscolherHabilidade(int32 Jogador, FName Habilidade);

    // Vale agora, para este jogador, nesta fase? Nas arenas e nos desafios, nunca: o recorde mede a mão.
    UFUNCTION(BlueprintPure, Category = "Jogo|Habilidades")
    bool TemHabilidade(int32 Jogador, FName Habilidade) const;

    // Data/NumerosDasHabilidades.csv; sem a tabela, os padrões do núcleo.
    PDS::Regras::FNumerosDaBrasa GetNumerosDaBrasa() const { return PDS::Regras::NumerosDaBrasa(NumerosDasHabilidades); }

    UFUNCTION(BlueprintPure, Category = "Jogo|Fases")
    int32 GetFaseAtual() const { return FaseAtual; }

    // Voltou ao menu depois de vencer a última fase (a tela mostra a vitória uma vez).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Fases")
    bool ConsumirVitoria();

    // A história acabou de ser vencida e a fase ainda está aberta (o resultado e a cena final): a pausa não abre,
    // porque recomeçar a última fase contaria a vitória duas vezes (placar, vitórias, final).
    UFUNCTION(BlueprintPure, Category = "Jogo|Fases")
    bool VenceuAHistoriaAgora() const { return bVenceu && FaseAtual > 0; }

    // ── Opções (WBP_Opcoes) ─────────────────────────────────────────────────────────────
    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    FPDSOpcoes GetOpcoes() const;

    // As opções padrão desta plataforma (no portátil, o texto maior): um "Restaurar padrão" usa estas, nunca um
    // FPDSOpcoes feito na mão.
    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    FPDSOpcoes GetOpcoesPadrao() const;

    // Guarda, aplica (tela cheia, qualidade, volume) e grava no disco. No fim, avisa o AoMudarOpcoes.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Opções")
    void DefinirOpcoes(const FPDSOpcoes& Novas);

    // As opções mudaram (pela pausa, no meio da luta): quem pintou algo com elas no BeginPlay pinta de novo (a cor e a
    // forma de cada jogador na paleta, o tamanho do texto de um widget já aberto).
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Opções")
    FPDSAoMudarOpcoes AoMudarOpcoes;

    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    bool QuerTremor() const { return Progresso.Opcoes.Tremor; }

    // ── Acessibilidade (Nucleo/PDSAcessibilidade.h) ─────────────────────────────────────
    // A cor do jogador (0 a 3) na paleta escolhida, pronta para o material (linear).
    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    FLinearColor GetCorDoJogador(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    EPDSFormaDoJogador GetFormaDoJogador(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    float GetTamanhoDoTexto() const { return Progresso.Opcoes.TamanhoDoTexto; }

    // Multiplica a força dos clarões dos efeitos (Niagara, faíscas, luz do golpe): 1 ligado, 0,35 desligado.
    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    float GetIntensidadeDosClaroes() const { return Progresso.Opcoes.Claroes ? 1.f : 0.35f; }

    // O clarão da tela inteira (GetOpacidadeDoClarao): desligado, nenhum. A tela inteira piscando é o que a opção
    // existe para evitar (fotossensibilidade).
    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    float GetIntensidadeDoClaraoDeTela() const { return Progresso.Opcoes.Claroes ? 1.f : 0.f; }

    // Mudo (a tecla M, como no protótipo): cala música e efeitos sem mexer nos volumes guardados. Vale até fechar
    // o jogo ou apertar de novo.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Som")
    void AlternarMudo();

    UFUNCTION(BlueprintPure, Category = "Jogo|Som")
    bool EstaMudo() const { return bMudo; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    bool QuerCameraLenta() const { return Progresso.Opcoes.CameraLenta; }

    // A força da vibração nas Opções (0 a 1). O controle do jogador já a aplica a cada pulso: o Blueprint só a mostra,
    // e não a liga no Force Feedback Scale (aplicada duas vezes, 30% viraria 9%).
    UFUNCTION(BlueprintPure, Category = "Jogo|Acessibilidade")
    float GetVibracao() const { return Progresso.Opcoes.Vibracao; }

    // Sem instância (teste no editor sem o jogo), a câmera lenta vale.
    static bool CameraLentaPermitida(const UObject* Contexto);
    // As legendas de som estão ligadas nas Opções? (Sem instância, não.)
    static bool QuerLegendasDeSom(const UObject* Contexto);

    UFUNCTION(BlueprintPure, Category = "Jogo|Opções")
    bool QuerSangue() const { return Progresso.Opcoes.Sangue; }

protected:
    // Já com o mundo de pé: é aqui que o som e a janela recebem as opções guardadas.
    virtual void OnStart() override;

public:
    // ── Placar local (Nucleo/PDSPlacar.h) ───────────────────────────────────────────────
    // A partida acabou: os pontos do grupo entram no placar se passarem do décimo. A linha entra já com as últimas
    // iniciais; o AoEntrarNoPlacar abre o WBP_Iniciais, que muda as letras com as funções abaixo. Sem ninguém ouvindo
    // o AoEntrarNoPlacar, a linha fica com as últimas iniciais e a edição nem abre (a partida não espera por uma tela
    // que não existe). Devolve a posição (0 a 9) ou -1.
    int32 AnotarNoPlacar(EPDSModoDoPlacar Modo, int64 Pontos, int32 Alcance);

    UPROPERTY(BlueprintAssignable, Category = "Jogo|Placar")
    FPDSAoEntrarNoPlacar AoEntrarNoPlacar;

    // Cada letra mudada ou confirmada (a tela redesenha).
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Placar")
    FPDSAoMudarIniciais AoMudarIniciais;

    UFUNCTION(BlueprintPure, Category = "Jogo|Placar")
    TArray<FPDSLinhaDoPlacar> GetPlacar(EPDSModoDoPlacar Modo) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Placar")
    bool EstaEscrevendoIniciais() const { return bEscrevendoIniciais; }

    // O WBP_Iniciais chama no Construct, já na tela: daí em diante o ouvido das teclas passa as letras de qualquer
    // jogador (o primeiro que mexer fica com elas até o fim; os outros não mexem). Os apertos do primeiro meio
    // segundo não contam (quem vinha martelando o soco não confirma as três letras sem ver).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Placar")
    void MostrarIniciais();

    // A linha que a última partida pôs no placar, uma vez: o menu chama ao chegar e abre o WBP_Placar na aba do modo,
    // com a linha da posição piscando. Falso se a partida não entrou no placar, ou se outra partida já começou.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Placar")
    bool ConsumirEntradaNoPlacar(EPDSModoDoPlacar& Modo, int32& Posicao);

    UFUNCTION(BlueprintPure, Category = "Jogo|Placar")
    FString GetIniciaisEmEdicao() const;

    // A letra sendo escolhida (0 a 2).
    UFUNCTION(BlueprintPure, Category = "Jogo|Placar")
    int32 GetLetraEmEdicao() const { return EditorDeIniciais.Cursor; }

    // Direcional para cima e para baixo: +1 ou -1. A letra só vai para a linha do placar com a terceira confirmada
    // (ou ao sair do mapa com a tela aberta): fechar o jogo no meio deixa as iniciais de antes.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Placar")
    void MudarLetraDoPlacar(int32 Passo);

    // Confirma a letra; depois da terceira, grava e devolve true (a tela fecha).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Placar")
    bool ConfirmarLetraDoPlacar();

    UFUNCTION(BlueprintCallable, Category = "Jogo|Placar")
    void VoltarLetraDoPlacar();

    // ── Trocar os botões (Nucleo/PDSControles.h) ────────────────────────────────────────
    // A tela de opções (um seletor de tecla por botão) chama isto. Grava, refaz os mapas de todos os monges e avisa.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Controles")
    EPDSResultadoDaTroca TrocarTecla(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao, FKey Tecla);

    // A tecla que vale agora (a trocada ou a do mapa do jogo). Vazia se o mapa ainda não foi lido.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    FKey GetTecla(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    bool TeclasMudadas(EPDSPerfilDeTeclas Perfil) const;

    UFUNCTION(BlueprintCallable, Category = "Jogo|Controles")
    void VoltarTeclasAoPadrao(EPDSPerfilDeTeclas Perfil);

    // As colunas que o WBP_Opcoes mostra: no PC, controle e os três teclados; no console, só o controle.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    TArray<EPDSPerfilDeTeclas> GetPerfisNasOpcoes() const;

    // O desenho da tecla do botão no perfil, em texto rico (como TrocarMarcasDeBotao): a coluna do controle no
    // desenho do controle do jogador (o que está na mão; se ele está no mouse, o último controle que usou; senão o
    // de outro jogador; senão Xbox; no console, o do console); as do teclado, em <tecla>. Vazio sem tecla (a tela
    // mostra um traço). Jogador: o índice de quem abriu as opções.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    FText GetDesenhoDoBotao(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao, int32 Jogador = 0) const;

    // O mesmo em texto ("Quadrado", "Shift"), para o leitor de tela.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    FText GetNomeDoBotao(EPDSPerfilDeTeclas Perfil, EPDSBotaoDoJogo Botao, int32 Jogador = 0) const;

    UPROPERTY(BlueprintAssignable, Category = "Jogo|Controles")
    FPDSAoMudarTeclas AoMudarTeclas;

    // A coluna das opções que vale agora para o jogador (0 a 3): o controle, se ele joga no controle; no teclado, o
    // teclado inteiro, ou as setas (jogador 1) e o WASD (jogador 2) com o teclado dividido.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    EPDSPerfilDeTeclas GetPerfilDoJogador(int32 Jogador = 0) const;

    // O jogador tem o golpe direcional no aparelho de agora: o analógico direito do controle; o teclado (inteiro ou
    // dividido) não tem por ora (PC-18). A lista de golpes esconde o direcional de quem não o tem.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    bool TemGolpeDirecional(int32 Jogador = 0) const;

    // O lutador lê o padrão dos mapas de controle (os assets) e passa para cá; e pega as teclas para montar os mapas.
    void AnotarPadraoDasTeclas(PDS::Regras::EPerfilDeTeclas Perfil, const PDS::Regras::FTeclasDoPerfil& Padrao);
    const PDS::Regras::FTeclas& GetTeclas() const { return Progresso.Teclas; }
    const PDS::Regras::FTeclas& GetPadroesDasTeclas() const { return PadroesDasTeclas; }
    // As teclas que não trocam (andar, golpe direcional, provocar, e as ocupadas por outra ação do mapa), para o
    // desenho das marcas {mover}, {direcional} e {provocar} e para a troca recusar. O lutador as lê dos mesmos mapas.
    void AnotarTeclasFixas(PDS::Regras::EPerfilDeTeclas Perfil, const PDS::Regras::FTeclasFixasDoPerfil& Fixas);

    // ── Desenho dos botões (Nucleo/PDSDesenhosDeBotao.h) ─────────────────────────────────
    // A família de botões do jogador: a do console, sempre; no PC, a do último aparelho que ele usou.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    EPDSFamiliaDeBotoes GetFamiliaDeBotoes(int32 Jogador = 0) const;

    // O texto com as marcas ({soco}, {poder}, {mover}...) trocadas pelo desenho do botão do jogador, em texto rico:
    // <img id="Xbox_Baixo"/> (o decorador de imagem do URichTextBlock lê a linha em DT_DesenhosDeBotao) ou
    // <tecla>Z</> (o estilo "tecla" da tabela de estilos). O WBP_Dica e o WBP_Carregamento usam este.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    FText TrocarMarcasDeBotao(const FText& Texto, int32 Jogador = 0) const;

    // O mesmo texto só com os nomes dos botões ("Cruz", "Shift"), para o leitor de tela e as legendas.
    UFUNCTION(BlueprintPure, Category = "Jogo|Controles")
    FText TrocarMarcasPorNomes(const FText& Texto, int32 Jogador = 0) const;

    UPROPERTY(BlueprintAssignable, Category = "Jogo|Controles")
    FPDSAoMudarFamiliaDeBotoes AoMudarFamiliaDeBotoes;

    // ── Conquistas (Nucleo/PDSConquistas.h, Data/Conquistas.csv) ─────────────────────────
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Conquistas")
    FPDSAoGanharConquista AoGanharConquista;

    // Soma num contador ("chefe.graoPresa", "esquivasPerfeitas"...) e confere as conquistas.
    UFUNCTION(BlueprintCallable, Category = "Jogo|Conquistas")
    void Medir(FName Medida, int64 Quanto = 1);

    // Contador que guarda o maior valor visto ("notaMaxima").
    UFUNCTION(BlueprintCallable, Category = "Jogo|Conquistas")
    void AnotarMedidaMaxima(FName Medida, int64 Valor);

    // Saiu do mapa com a tela de iniciais aberta: fica o que já estava escrito e salva (AbrirFase e IrParaMenu já
    // chamam; quem abre mapa por fora, também).
    void FecharIniciais();

    // O maior combo de um monge (vai para as estatísticas).
    void AnotarCombo(int32 Contagem);

    // Estatísticas que só a luta vê: o tempo jogado (o diretor soma a cada quadro), os itens pegos e as vidas
    // perdidas. Só na memória; gravam com o resto na próxima passagem de fase.
    void SomarTempoJogado(float Segundos);
    // O item pego e a queda do monge contam nas estatísticas, menos na sala de treino (o diretor dela tem a fase 0).
    static void ContarItemPor(const UObject* Contexto);
    static void ContarQuedaPor(const UObject* Contexto);

    // Atalhos para quem só tem um ator ou componente na mão (sem instância, não faz nada).
    static void MedirPor(const UObject* Contexto, FName Medida, int64 Quanto = 1);
    static void AnotarMaximoPor(const UObject* Contexto, FName Medida, int64 Valor);

    // Para a tela de conquistas: na ordem da tabela.
    UFUNCTION(BlueprintPure, Category = "Jogo|Conquistas")
    TArray<FName> GetConquistas() const;

    // Oculta e ainda não ganha: "???".
    UFUNCTION(BlueprintPure, Category = "Jogo|Conquistas")
    FText GetNomeDaConquista(FName Id) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Conquistas")
    FText GetDescricaoDaConquista(FName Id) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Conquistas")
    bool EstaGanha(FName Id) const;

    // 0 a 1, para a barra.
    UFUNCTION(BlueprintPure, Category = "Jogo|Conquistas")
    float GetFracaoDaConquista(FName Id) const;

    UFUNCTION(BlueprintPure, Category = "Jogo|Conquistas")
    int32 GetConquistasGanhas() const;

    // ── Dicas que ensinam jogando (Nucleo/PDSDicas.h, Data/Dicas.csv) ───────────────────
    UPROPERTY(BlueprintAssignable, Category = "Jogo|Dicas")
    FPDSAoMostrarDica AoMostrarDica;

    UPROPERTY(BlueprintAssignable, Category = "Jogo|Dicas")
    FPDSAoEsconderDica AoEsconderDica;

    // Aconteceu algo que uma dica explica ("inimigoTonto", "chiCheio"...). Com as dicas desligadas, nada. Jogador:
    // quem disparou (o AoMostrarDica o devolve, para os botões do texto serem os do aparelho dele); -1, do grupo.
    // Urgente: entra na frente e tira a da tela (a cena final do chefe dura 2 s e não espera a fila).
    UFUNCTION(BlueprintCallable, Category = "Jogo|Dicas")
    void AvisarDica(FName Gatilho, int32 Jogador = -1, bool bUrgente = false);

    // Pelo componente, ator ou controle de quem disparou: o jogador sai do controle dono dele (inimigo, item ou
    // diretor dão -1).
    static void AvisarDicaPor(const UObject* Contexto, FName Gatilho, bool bUrgente = false);

    // O diretor da fase passa o tempo das dicas a cada quadro em que a luta corre.
    void PassarTempoDasDicas(float DeltaSeconds);

    // A luta parou (cena, resultado, santuário) ou as dicas foram desligadas: a da tela some e a fila se esvazia.
    void EsconderDicas();

    // ── Tela de carregamento (Nucleo/PDSCarregamento.h, Data/Carregamento.csv) ──────────────
    // O WBP_Carregamento: criado a cada fase que abre e mostrado pelo MoviePlayer enquanto o mapa carrega (fora do
    // editor). Vazio: sem tela (o carregamento fica na última imagem, como antes). Ir ao menu não mostra a tela.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jogo|Carregamento")
    TSubclassOf<UUserWidget> TelaDeCarregamento;

    // A frase sorteada para esta fase (com as marcas de botão das dicas) e se é da história ou um conselho.
    UFUNCTION(BlueprintPure, Category = "Jogo|Carregamento")
    FText GetFraseDoCarregamento() const { return FraseDoCarregamento; }

    UFUNCTION(BlueprintPure, Category = "Jogo|Carregamento")
    bool FraseDoCarregamentoEDaHistoria() const { return bFraseDaHistoria; }

    // "Bambuzal da Névoa".
    UFUNCTION(BlueprintPure, Category = "Jogo|Carregamento")
    FText GetNomeDaFaseDoCarregamento() const { return NomeDaFaseCarregando; }

private:
    // Tudo o que vale ao trocar de fase, menos abrir o mapa (que sai em Mapa).
    bool PrepararFase(int32 Fase, FString& Mapa);
    // A tela de carregamento: sorteada quando a fase abre, posta no MoviePlayer quando o mapa começa a carregar.
    void SortearFraseDoCarregamento(int32 Fase, const FString& NomeDaFase);
    void QuandoComecarACarregar(const FString& Mapa);
    void QuandoTerminarDeCarregar(UWorld* Mundo);
    std::vector<PDS::Regras::FFraseDeCarregamento> FrasesDeCarregamento;
    bool bMostrarCarregamento = false;
    FText FraseDoCarregamento;
    bool bFraseDaHistoria = false;
    float TempoDaFraseDoCarregamento = 0.f;
    FText NomeDaFaseCarregando;
    std::string UltimaFraseDoCarregamento;
    UPROPERTY()
    TObjectPtr<UUserWidget> WidgetDeCarregamento;

    // Confere a tabela; avisa e grava se saiu alguma nova.
    void ConferirAgora();
    // Grava em segundo plano (Nucleo/PDSGravacao.h): uma de cada vez, só a mais nova esperando, com o aviso de
    // "salvando". SalvarNaHora grava já, na thread do jogo: para o jogo indo para o fundo e o fechamento (o "Sair" do
    // PC fecha o jogo, que passa pelo Shutdown). bReabrir: o jogo segue depois (foi para o fundo).
    void Salvar() const;
    void SalvarNaHora(bool bReabrir) const;
    bool PassarTempoDoSalvo(float DeltaSeconds);
    FTSTicker::FDelegateHandle RelogioDoSalvo;
    void GravarEmSegundoPlano(const std::string& Texto) const;
    void QuandoGravou(bool bDeuCerto) const;
    bool GravarBytesNaHora(const std::string& Texto) const;
    void TirarOArquivoAntigo() const;
    mutable PDS::Regras::FGravacao Gravacao;
    // O começo (relógio real) da gravação em segundo plano em curso: a resposta de outra (uma que passou do tempo
    // limite e já foi dada por falha) é ignorada.
    mutable double InicioDaGravacaoEmCurso = -1.0;
    void AplicarOpcoes();
    void AplicarSom();
    void PrepararEscolha(int32 Inicio, EPDSArena Arena = EPDSArena::Nenhuma);
    // O arquivo de texto antigo (Saved/Progresso.txt), lido só para trazer o progresso de antes no PC.
    FString CaminhoDoProgresso() const;
    // O progresso vai no salvo da plataforma (SaveDataToSlot): no PC, em Saved/SaveGames; nos consoles, no espaço do
    // usuário. Do usuário que abriu o jogo, com uma cópia de reserva.
    // Diz também o que deu (Nucleo/PDSGravacao.h): se a plataforma não entregou um salvo que existe, tenta de novo
    // (até 3 vezes) e, falhando, o jogo não grava por cima nesta vez; se veio estragado, guarda uma cópia (NomeDoSalvo
    // + "_Estragado", ou "_Estragado2" e assim por diante, sem apagar a anterior) e começa do padrão; se a cópia não
    // grava, é como se não tivesse lido (não grava por cima).
    std::string LerTextoSalvo(PDS::Regras::EResultadoDaLeitura& Resultado) const;
    PDS::Regras::EResultadoDaLeitura LeituraDoSalvo = PDS::Regras::EResultadoDaLeitura::Novo;
    bool bAvisoDeEstragadoVisto = false;
    static const FString NomeDoSalvo;
    static const FString NomeDaReserva;
    static int32 UsuarioDoSalvo();

    // ── Conquistas na plataforma (Steam; nos consoles, a mesma interface) ──
    // Pelo Online Subsystem da Unreal: entra com o usuário, consulta as conquistas (a Steam exige antes de gravar),
    // e então grava as ganhas, pelo nome de API (NomeDeApiDaConquista). Sem subsistema (ou sem conquistas nele),
    // não faz nada. Ao ficar pronto, regrava todas as ganhas (as do jogo sem internet sobem depois).
    void PrepararConquistasDaPlataforma();
    void QuandoEntrouNaPlataforma(int32 Usuario, bool bOk, const FUniqueNetId& Id, const FString& Erro);
    void QuandoConsultouConquistas(const FUniqueNetId& Id, const bool bOk);
    void DestravarNaPlataforma(const std::string& IdDaConquista);
    void EnviarConquistasDaPlataforma();
    void QuandoGravouConquistas(const FUniqueNetId& Id, bool bOk, TArray<FString> Enviadas);
    class IOnlineSubsystem* ObterPlataforma() const;
    bool bPlataformaPronta = false;
    bool bConsultandoAPlataforma = false;
    bool bDesligando = false;
    int32 UsuarioDaPlataforma = 0;
    TArray<FString> ConquistasParaAPlataforma;     // nomes de API
    FDelegateHandle AvisoDeEntrada;

    // O console vai dormir (ou o jogo vai para o fundo no celular do sistema): grava já.
    void QuandoForParaOFundo();

    PDS::Regras::FProgresso Progresso;
    bool bMudo = false;
    // Vetor do C++ padrão (não TArray): o FMelhoria tem std::string.
    std::vector<PDS::Regras::FMelhoria> Melhorias;
    std::vector<PDS::Regras::FHabilidade> Habilidades;
    std::vector<PDS::Regras::FNumeroDaHabilidade> NumerosDasHabilidades;
    std::vector<PDS::Regras::FConquista> TabelaDeConquistas;
    std::vector<PDS::Regras::FDica> TabelaDeDicas;
    std::vector<PDS::Regras::FMetaDaFase> MetasDasFases;
    PDS::Regras::FTeclas PadroesDasTeclas;
    PDS::Regras::FTeclasFixas TeclasFixas;

    // O desenho dos botões: a família que cada jogador viu por último (para só avisar quando muda).
    EPDSFamiliaDeBotoes FamiliaVista[PDS::Regras::MaximoDeJogadores] = {};
    // O último controle de cada jogador (Teclado se nunca usou um), para a coluna do controle nas opções.
    EPDSFamiliaDeBotoes UltimoControle[PDS::Regras::MaximoDeJogadores] = {};
    PDS::Regras::EFamiliaDeBotoes FamiliaDaColuna(EPDSPerfilDeTeclas Perfil, int32 Jogador) const;
    EPDSFamiliaDeBotoes CalcularFamiliaDeBotoes(int32 Jogador) const;
    PDS::Regras::EPerfilDeTeclas PerfilDoJogador(int32 Jogador) const;
    void RecalcularFamilias();
    PDS::Regras::FDistribuicao DistribuicaoDosControles;
    UFUNCTION()
    void QuandoMudouOAparelho(const FPlatformUserId Usuario, const FInputDeviceId Aparelho);
    std::vector<PDS::Regras::FTraje> TabelaDeTrajes;
    std::vector<PDS::Regras::FModificador> TabelaDeModificadores;
    std::vector<PDS::Regras::FFichaDoBestiario> TabelaDoBestiario;
    std::vector<PDS::Regras::FReliquia> TabelaDeReliquias;
    // A linha da tabela, sem diferenciar maiúsculas (o FName do editor não diferencia).
    const PDS::Regras::FReliquia* ReliquiaDoId(FName Id) const;
    std::vector<PDS::Regras::FItemDosCreditos> ItensDosCreditos;
    PDS::Regras::FRolagem RolagemDosCreditos;
    // Nome e se é chefe, de Data/Lutadores.csv (a instância vive também no menu, sem o subsistema da luta).
    std::vector<PDS::Regras::FLutador> LutadoresDoBestiario;
    const PDS::Regras::FLutador* AcharLutadorDaTabela(FName IdDoLutador) const;
    PDS::Regras::FEfeitoDoDia EfeitoDoDia;
    bool bDesafioDoDia = false;
    bool bDesafioDosQuatro = false;
    bool bFaseAvulsa = false;
    // Novo jogo começado: a fase 1 abre com o prólogo (não vai para o salvo: continuar não repete).
    bool bPrologoPendente = false;
    // O Novo jogo só vale ao começar a luta: quem volta da escolha para o menu não perde a volta salva nem a dificuldade.
    bool bNovoJogoPendente = false;
    bool bMestreDoNovoJogo = false;
    PDS::Regras::ENivelDeDificuldade NivelDoNovoJogo = PDS::Regras::ENivelDeDificuldade::Normal;
    float TempoJogadoQueSobra = 0.f;     // fração de segundo ainda não somada
    static PDS::Regras::FData Hoje();
    // O dia em que o desafio abriu: a partida que passa da meia-noite conta no dia dos modificadores que teve.
    PDS::Regras::FData DiaDoDesafio;
    // O dia em que a escolha abriu para o desafio do dia: o menu mostrou os modificadores dele.
    PDS::Regras::FData DiaDaEscolha;
    PDS::Regras::FData DiaEmVista() const;
    bool AbrirDesafioDoDiaEm(const PDS::Regras::FData& Dia);
    EPDSArena ArenaDaEscolha = EPDSArena::Nenhuma;
    PDS::Regras::FEditorDeIniciais EditorDeIniciais;
    bool bEscrevendoIniciais = false;
    EPDSModoDoPlacar ModoEmEdicao = EPDSModoDoPlacar::Historia;
    int32 PosicaoEmEdicao = -1;
    void EscreverIniciaisNaLinha();
    // Os confirmar seguros agora (usuário do aparelho e tecla), para os créditos.
    TArray<TPair<int32, FKey>> ConfirmarSegurados;
    // A tela das iniciais está aberta (MostrarIniciais): o ouvido das teclas comanda as letras.
    bool bIniciaisNaTela = false;
    double InicioDasIniciais = 0.0;
    int32 DonoDasIniciais = -1;
    bool ComandarIniciais(int32 Jogador, PDS::Regras::EComandoDaEscolha Comando, bool bRepeticao);
    // A última entrada no placar, para o menu mostrar (ConsumirEntradaNoPlacar).
    bool bEntradaParaMostrar = false;
    EPDSModoDoPlacar ModoParaMostrar = EPDSModoDoPlacar::Historia;
    int32 PosicaoParaMostrar = -1;
    PDS::Regras::FMostradorDeDicas MostradorDeDicas;
    int64 ExperienciaDaUltimaFase = 0;
    PDS::Regras::FEscolha Escolha;
    PDS::Regras::FJogadorSalvo Salvos[PDS::Regras::MaximoDeJogadores];
    bool bTemSalvo[PDS::Regras::MaximoDeJogadores] = { false, false, false, false };
    // O que cada um trouxe para a fase que acabou de ser vencida: recomeçá-la pela pausa, na espera da próxima, volta
    // a isto, e não ao que tinham na saída (senão os pontos e o recorde inflam a cada volta).
    PDS::Regras::FJogadorSalvo SalvosDaEntrada[PDS::Regras::MaximoDeJogadores];
    bool bTemSalvoDaEntrada[PDS::Regras::MaximoDeJogadores] = { false, false, false, false };
    int32 FaseVencidaAgora = 0;
    // O caminho do grupo como estava ao entrar na fase atual: recomeçá-la (vencida ou não) volta a ele.
    PDS::Regras::FCaminho CaminhoDaEntrada;
    bool bTemCaminhoDaEntrada = false;
    bool bTecladoDividido = false;
    // Como o teclado e os controles se repartem nesta partida (no PC).
    PDS::Regras::EArranjoDosControles Arranjo = PDS::Regras::EArranjoDosControles::ControleNoUm;
    PDS::Regras::EArranjoDosControles ArranjoAgora() const;
    bool PodeJogarCom(int32 Jogador, bool bNovatoNoControleZero) const;
    bool EntrarJogadorCom(int32 Jogador, bool bNovatoNoControleZero);
    mutable int32 ControlesNoLog = -1;
    // O ouvido das teclas (FPDSOuvidoDasTeclas, um pré-processador de entrada do Slate) e o que ele anota do usuário
    // 0, que no PC junta o teclado e o controle 0: quando o teclado e o controle 0 foram usados por último (o Start
    // do controle não conta: é com ele que quem chega entra).
    TSharedPtr<IInputProcessor> Ouvido;
    double UltimaTeclaDoTeclado = 0.0;
    double UltimoUsoDoControleZero = 0.0;
    bool UmEstaNoTeclado() const { return UltimaTeclaDoTeclado > UltimoUsoDoControleZero; }
    // A tela da escolha está aberta (de PrepararEscolha até ComecarLuta, IrParaMenu ou a volta do jogador 0).
    bool bEscolhaAberta = false;
    bool bEixoDaEscolhaInclinado[PDS::Regras::MaximoDeJogadores] = { false, false, false, false };
    // O jogador que joga com este aparelho na escolha (-1: ninguém).
    int32 JogadorDoAparelho(int32 Usuario, bool bDoControle, bool bDoWasd) const;
    bool ComandarEscolha(int32 Jogador, PDS::Regras::EComandoDaEscolha Comando, bool bNovatoNoControleZero);
    int32 FaseDeInicio = 1;
    int32 FaseAtual = 0;
    int32 ProximaFase = 0;
    bool bVenceu = false;
};
