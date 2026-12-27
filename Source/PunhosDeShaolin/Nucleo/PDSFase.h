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

// O jeito de cada luta (docs/caminho-vivo.md). Sem a coluna Tipo, o cerco de sempre: tranca, e entram pelos dois lados.
enum class ETipoDeLuta
{
    Cerco,          // o caminho fecha e vem gente dos dois lados
    Ocupados,       // já estavam ali, fazendo algo; notam quem chega
    Passagem,       // já estavam ali, guardando um lugar: o atirador não sai do posto
    Emboscada,      // saltam em volta do grupo
    Correndo,       // vêm atrás enquanto se foge de algo
    ChefeMenor,     // o primeiro da lista é um inimigo forte, com nome
    Fuga,           // um só, que vê o grupo e corre para avisar a luta seguinte
};

struct FLugarDaLuta
{
    float Eixo = 0;             // cm a partir da Distancia da luta
    float Lado = 0;             // cm para a direita do caminho
};

struct FOnda
{
    int Fase = 0;
    int Ordem = 0;
    float Distancia = 0;        // cm do início da fase até onde a onda dispara
    std::vector<std::pair<std::string, int>> Inimigos;   // ("sombra", 2), ("garra", 1)
    std::string Chefe;          // vazio se a onda não tem chefe
    ETipoDeLuta Tipo = ETipoDeLuta::Cerco;
    std::string Fazendo;        // comer, conversar ou vigiar: o que faziam antes de notar o grupo
    std::vector<FLugarDaLuta> Lugares;  // "0:-60 120:70": onde cada um já estava, na ordem da lista
    std::string NomeDoChefe;    // o do chefe menor, na barra de vida
    std::string Barreira;       // o que fecha o caminho à vista quando a luta tranca ("raizes"); vazio, nada
};

// Já estão no mapa antes de o grupo chegar.
bool JaEstavamAli(ETipoDeLuta Tipo);
bool Tranca(const FOnda& Onda);
// A fase usa os jeitos novos: a tela não conta "ONDA 1/5".
bool FaseViva(const std::vector<FOnda>& OndasDaFase);

std::vector<FFase> LerFases(const std::string& Csv, std::vector<std::string>& Erros);
// Lê Data/Ondas.csv; a coluna Inimigos é "sombrax2 garrax1". As ondas de cada fase saem em ordem.
std::vector<FOnda> LerOndas(const std::string& Csv, std::vector<std::string>& Erros);

const FFase* AcharFase(const std::vector<FFase>& Fases, int Numero);
std::vector<FOnda> OndasDaFase(const std::vector<FOnda>& Ondas, int Fase);

// Quem nasce na onda (sem o chefe). Um a mais por jogador além do primeiro (até 4 jogadores), revezando os tipos
// da onda, ou Sombra numa onda só de chefe.
constexpr int MaximoDeJogadores = 4;
std::vector<std::string> QuemNasce(const FOnda& Onda, int Jogadores);

// Quem ia avisar foi derrubado antes de escapar (`Calado`, o tipo dele): a luta seguinte vem com um a menos desse tipo.
std::vector<std::string> SemQuemFoiCalado(std::vector<std::string> Lista, const std::string& Calado);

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
    bool Solta = false;         // luta andando sem trancar a arena
    int Postas = 0;             // até que luta (sem ela) os que já estavam ali foram postos no mapa
};

enum class EEventoDaFase
{
    Nada,
    OndaComecou,        // a ponte faz nascer QuemNasce(onda) e o chefe; arena trancada
    OndaVencida,        // arena aberta: "siga"
    CaminhoLivre,       // a última onda caiu
    FaseConcluida,
    Notaram,            // quem já estava ali viu o grupo: a luta começa, sem ninguém nascer
};

// Um passo. `Avanco`: cm do jogador mais adiantado (dispara a onda e conclui a fase); `Media`: média dos jogadores
// vivos (centro da arena, como no protótipo); `InimigosVivos`: todos no mapa, invocados também, menos os que ainda não
// notaram o grupo e são de uma luta mais adiante. `Notaram`: alguém da luta atual já viu o grupo (ou levou um golpe).
EEventoDaFase AvancarFase(FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Comprimento,
                          float Avanco, float Media, int InimigosVivos, bool Notaram = false);

// ── Quem já estava ali ───────────────────────────────────────────────────────────────────
constexpr float AntesDeVer = 2600.f;            // cm antes da luta: postos no lugar bem fora da tela
constexpr float DistanciaParaNotar = 620.f;     // cm, de frente
constexpr float DistanciaDeCostas = 240.f;      // cm, pelas costas
constexpr float DemoraDoAviso = 0.45f;          // s para o vizinho reagir a quem notou
constexpr float DistanciaParaDesistir = 2300.f; // cm atrás do último monge: já não se vê

// A luta a pôr no mapa agora (cada uma sai uma vez), ou -1.
int QuemPorNoLugar(FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Avanco);
// `Frente`: cosseno entre para onde ele olha e onde o monge está (1 de frente, -1 de costas).
bool NotaOMonge(float Distancia, float Frente);
// O grupo passou e ele ficou longe para trás: larga a perseguição.
bool DesisteDoGrupo(float EixoDele, float EixoDoUltimoMonge);
// Quem corre para avisar já saiu da tela, à frente do grupo.
constexpr float DistanciaDaFuga = 1700.f;       // cm
bool FugiuDeVez(float EixoDele, float AvancoDoGrupo);
// O trecho da corrida, da largada até a luta seguinte começar (o que persegue o grupo só corre aqui).
bool NaCorrida(const FEstadoDaFase& Estado, const std::vector<FOnda>& OndasDaFase, float Avanco);
// Vezes a vida da tabela do primeiro da lista, no chefe menor.
float VidaDoChefeMenor(int Jogadores);

// Com a arena trancada, onde cada jogador pode estar (cm no eixo da fase); sem trancar, do início ao fim.
void LimitesDoJogador(const FEstadoDaFase& Estado, float Comprimento, float& Minimo, float& Maximo);

// O inimigo jogado por um golpe para na parede da arena: além dela ele levantaria tonto onde o monge não chega. Quem ainda
// estava lá fora (vinha entrando) não vai mais longe do que já estava. Antes e Agora: cm no eixo, um quadro atrás e neste.
float EixoDoJogado(const FEstadoDaFase& Estado, float Antes, float Agora);

// Quem atira de longe recua do monge: com a arena trancada, só até onde o monge também chega (senão a onda não acaba).
float EixoNaArena(const FEstadoDaFase& Estado, float Eixo);

// Com a porta da arena já fechada, quem ficou do lado de fora é trazido para dentro, até Passo cm neste quadro: a lança do
// Guarda alcança o monge através da porta, e o monge não alcança o Guarda. Quem está dentro fica onde está.
constexpr float FolgaDaPorta = 40.f;       // cm entre a porta e o meio do corpo
float EixoComPortaFechada(const FEstadoDaFase& Estado, float Eixo, float Passo);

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
