// PUNHOS DE SHAOLIN — o golpe final de cada chefe. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada chefe acaba do jeito que a história manda (PDSChefe.h). Na hora do fim, a câmera fecha e entra uma cena curta
// com botões no tempo: o botão aparece sobre o monge um pouco antes (AvisoDoPasso) e vale apertar dentro da janela.
// Acertou, o monge faz aquele pedaço da cena; errou ou deixou passar, sai o pedaço de falha e a cena segue. A cena
// nunca trava a história: o chefe cai (ou foge, ou se rende) de qualquer jeito. O que muda são os pontos, a nota de
// estilo e a beleza da cena. Tudo em Data/GolpesFinais.csv:
//   - Mestre Sombra (foge): Atrás da Fumaça, os monges alcançam o Mestre antes da bomba;
//   - Grão-Presa (morre): Quebra-Couraça, no lugar da finalização do monge quando ela está tonta;
//   - Gigante da Cisterna (se rende): Acalmar o Guardião, só defesas: segurar as pancadas até ele ajoelhar;
//   - Feiticeiro liberto (o Conjunto quebrou a proteção): Dragão e Montanha, os passos alternam entre os monges.
//
// No cooperativo, qualquer monge pode acertar um passo, a não ser que a linha alterne (passo i do monge i % monges).
// Quem aperta o botão errado, ou cedo demais, perde aquele passo (os outros ainda podem acertar).
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EBotaoDoFim { Soco, Chute, Agarrar, Defesa, Poder };

constexpr float AvisoDoPasso = 0.5f;    // s antes do tempo do passo em que o botão aparece
constexpr int MaximoDeMongesNoFim = 4;

struct FPassoDoFim
{
    float Tempo = 0;            // s desde o começo da cena: o centro da janela
    EBotaoDoFim Botao = EBotaoDoFim::Soco;
};

struct FGolpeFinal
{
    std::string Chefe;          // o lutador do chefe (Data/Chefes.csv)
    std::string Id;
    std::string Nome;
    float Duracao = 3.f;        // s da cena inteira
    std::vector<FPassoDoFim> Passos;    // em ordem de tempo
    float Janela = 0.3f;        // s para cada lado do tempo do passo
    int PontosPorPasso = 150;
    int PontosPerfeito = 400;   // além dos passos, se acertou todos
    bool Alterna = false;       // cada passo é de um monge (no solo, todos do mesmo)
};

// Lê Data/GolpesFinais.csv. Passos: "0.7:soco 1.3:chute". Os passos têm de vir em ordem, com as janelas sem se
// encostar, e caber na cena. Linha com erro não entra.
std::vector<FGolpeFinal> LerGolpesFinais(const std::string& Csv, std::vector<std::string>& Erros);
const FGolpeFinal* AcharGolpeFinal(const std::vector<FGolpeFinal>& Todos, const std::string& Chefe);
bool LerBotaoDoFim(const std::string& Texto, EBotaoDoFim& Saida);

// ── A cena rodando ───────────────────────────────────────────────────────────────────────
enum class EResultadoDoPasso { Pendente, Acertou, Errou };

struct FCenaFinal
{
    FGolpeFinal Golpe;
    int Monges = 1;             // quantos monges vivos entraram na cena (1 a 4)
    float Tempo = 0;
    std::vector<EResultadoDoPasso> Resultados;  // um por passo
    std::vector<bool> Mostrado;                 // o aviso do passo já saiu
    int PerdeuOPasso = 0;       // bits: o monge i errou o passo atual e não pode mais tentar nele
    int Acertos = 0;
    bool Acabou = false;
};

enum class EEventoDaCena
{
    Mostrar,    // acender o botão do passo sobre o monge (ou sobre todos, se qualquer um pode)
    Acertou,    // tocar o pedaço da cena do passo
    Vacilou,    // um monge errou o botão ou apertou cedo: o botão dele fica vermelho, o passo segue para os outros
    Errou,      // o passo falhou (a janela passou ou todos vacilaram): tocar o pedaço de falha
    Fim,        // a cena acabou: aplicar o fim do chefe
};

struct FEventoDaCena
{
    EEventoDaCena Tipo = EEventoDaCena::Fim;
    int Passo = -1;
    int Monge = -1;             // quem acertou, vacilou ou fez falhar (-1: ninguém, a janela passou)
};

FCenaFinal ComecarCenaFinal(const FGolpeFinal& Golpe, int Monges);
// De quem é o passo: -1 se qualquer monge pode.
int MongeDoPasso(const FCenaFinal& Cena, int Passo);
// O primeiro passo ainda pendente (-1 se nenhum).
int PassoAtual(const FCenaFinal& Cena);
// Passa o tempo e devolve, em ordem, o que aconteceu neste quadro (avisos, janelas que passaram, o fim).
std::vector<FEventoDaCena> AvancarCenaFinal(FCenaFinal& Cena, float Dt);
// Um monge apertou um botão. Devolve Acertou, ou Vacilou (e Errou, se ninguém mais pode acertar), ou nada se o
// aperto não conta (antes do aviso, passo de outro monge, monge que já vacilou neste passo, cena acabada).
std::vector<FEventoDaCena> ApertarNaCena(FCenaFinal& Cena, int Monge, EBotaoDoFim Botao);
bool CenaPerfeita(const FCenaFinal& Cena);
int PontosDaCena(const FCenaFinal& Cena);

} // namespace Regras
} // namespace PDS
