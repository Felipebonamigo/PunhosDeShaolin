// PUNHOS DE SHAOLIN — a fase: ondas, arena trancada, vidas, itens. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Porta de dispararOnda, atualizarOndas, limparMortos e atualizarItens do protótipo (web/js/motor.js). A fase anda
// num eixo só (como o protótipo andava da esquerda para a direita): a ponte mede quanto o jogador mais adiantado
// avançou desde o início da fase, em cm, e daqui saem os eventos (onda começou, onda vencida, fase concluída).
#pragma once

#include "PDSEsquiva.h"     // FPlano
#include "PDSIa.h"
#include "PDSRegras.h"

#include <string>
#include <utility>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Tabelas ──────────────────────────────────────────────────────────────────────────────
struct FFase
{
    int Numero = 0;
    std::string Nome;
    std::string Cenario;
    float Comprimento = 0;      // cm do início até o fim da fase
    std::string Mapa;           // nível da Unreal (L_Fase1_Patio)
};

struct FOnda
{
    int Fase = 0;
    int Ordem = 0;
    float Distancia = 0;        // cm do início da fase até onde a onda dispara
    std::vector<std::pair<std::string, int>> Inimigos;   // ("sombra", 2), ("garra", 1)
    std::string Chefe;          // vazio se a onda não tem chefe
};

std::vector<FFase> LerFases(const std::string& Csv, std::vector<std::string>& Erros);
// Lê Data/Ondas.csv; a coluna Inimigos é "sombrax2 garrax1". As ondas de cada fase saem em ordem.
std::vector<FOnda> LerOndas(const std::string& Csv, std::vector<std::string>& Erros);

const FFase* AcharFase(const std::vector<FFase>& Fases, int Numero);
std::vector<FOnda> OndasDaFase(const std::vector<FOnda>& Ondas, int Fase);

// Quem nasce na onda (sem o chefe). Um a mais por jogador além do primeiro (até 4 jogadores), revezando os tipos
// da onda, ou Sombra numa onda só de chefe.
constexpr int MaximoDeJogadores = 4;
std::vector<std::string> QuemNasce(const FOnda& Onda, int Jogadores);

// Onde entra, de lado: o lugar sorteado ou, com alguém ali, o livre mais perto dele. Ocupados: quem já está em campo,
// relativo ao ponto de entrada (X ao longo do caminho; Y é o lado). Sem lugar livre, fica o sorteado.
constexpr float EspacoNaEntrada = 130.f;    // cm entre dois que entram (duas cápsulas do Bruto e a folga)
float LadoLivreNaEntrada(float Sorteado, const std::vector<FPlano>& Ocupados, float MeiaProfundidade);

// ── Andamento ────────────────────────────────────────────────────────────────────────────
constexpr float LarguraDaArena = 2400.f;    // cm: a tela do protótipo (960 px)
constexpr float FolgaDoFim = 200.f;         // cm antes do fim para concluir (80 px)

struct FEstadoDaFase
{
    int Onda = 0;               // próxima onda (ou a atual, se travado)
    bool Travado = false;       // arena trancada até a onda acabar
    float CentroDaArena = 0;    // cm, no eixo da fase
    bool Concluida = false;
};

enum class EEventoDaFase
{
    Nada,
    OndaComecou,        // a ponte faz nascer QuemNasce(onda) e o chefe; arena trancada
    OndaVencida,        // arena aberta: "siga"
    CaminhoLivre,       // a última onda caiu
    FaseConcluida,
};

// Um passo. `Avanco`: cm do jogador mais adiantado (dispara a onda e conclui a fase); `Media`: média dos jogadores
// vivos (centro da arena, como no protótipo); `InimigosVivos`: todos no mapa, invocados também.
EEventoDaFase AvancarFase(FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Comprimento,
                          float Avanco, float Media, int InimigosVivos);

// Com a arena trancada, onde cada jogador pode estar (cm no eixo da fase); sem trancar, do início ao fim.
void LimitesDoJogador(const FEstadoDaFase& Estado, float Comprimento, float& Minimo, float& Maximo);

// O inimigo jogado por um golpe para na parede da arena: além dela ele levantaria tonto onde o monge não chega. Quem ainda
// estava lá fora (vinha entrando) não vai mais longe do que já estava. Antes e Agora: cm no eixo, um quadro atrás e neste.
float EixoDoJogado(const FEstadoDaFase& Estado, float Antes, float Agora);

// Quem atira de longe recua do monge: com a arena trancada, só até onde o monge também chega (senão a onda não acaba).
float EixoNaArena(const FEstadoDaFase& Estado, float Eixo);

// ── Vidas ────────────────────────────────────────────────────────────────────────────────
constexpr int VidasIniciais = 3;
constexpr float TempoParaRenascer = 1.6f;
constexpr float InvulneravelAoRenascer = 2.5f;
constexpr int ChiAoRenascer = 30;           // renasce com pelo menos isto
constexpr float VidaMinimaNaProximaFase = 0.5f;

enum class EDepoisDaMorte { Esperar, Renascer, Fora };

// Morto há `TempoMorto` s com `Vidas` restantes (já descontada esta morte).
EDepoisDaMorte DepoisDaMorte(float TempoMorto, int Vidas);

struct FSituacaoDoJogador
{
    bool Vivo = true;
    int Vidas = VidasIniciais;
};

// Fim de jogo: ninguém vivo e ninguém com vida para renascer.
bool FimDeJogo(const std::vector<FSituacaoDoJogador>& Jogadores);

// ── Itens ────────────────────────────────────────────────────────────────────────────────
enum class EItem { Nenhum, Cha, Pergaminho };

constexpr float ChanceDeItem = 0.14f;
constexpr float VidaDoCha = 35.f;
constexpr int ChiDoPergaminho = 60;
constexpr int PontosDoItem = 50;
constexpr float PrecisaDeVida = 0.6f;       // abaixo disto, o item que cai é chá

// O que cai de um inimigo derrotado (chefe não solta item: ele já é o prêmio).
EItem SortearItem(bool Chefe, bool AlguemPrecisaDeVida, FAleatorio& Rng);

// Pega o item: chá cura, pergaminho enche chi; os dois dão pontos.
void PegarItem(EItem Item, float& Vida, float VidaMax, FCombo& Combo);

} // namespace Regras
} // namespace PDS
