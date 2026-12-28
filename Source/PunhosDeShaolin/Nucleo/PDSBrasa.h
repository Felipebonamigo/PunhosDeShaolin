// PUNHOS DE SHAOLIN — o Rastro de Brasa do Long: o chão por onde o Sopro passa fica em chamas. Regras puras, sem Unreal
// (ver PDSRegras.h).
//
// docs/arvore-de-habilidades.md. O fogo cai em pontos ao longo do caminho do Sopro e cada ponto se apaga no seu tempo:
// o corredor esfria na ordem em que nasceu. Quem pisa é interrompido no primeiro passo e, enquanto fica, só queima: o
// fogo cobra a passagem sem prender ninguém. Os números moram em Data/NumerosDasHabilidades.csv.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// ── Os números das habilidades (servem a todas) ──────────────────────────────────────────
struct FNumeroDaHabilidade
{
    std::string Habilidade;         // o id em Data/Habilidades.csv
    std::string Numero;             // duracao, alcance, dano...
    float Valor = 0;
};

std::vector<FNumeroDaHabilidade> LerNumerosDasHabilidades(const std::string& Csv, std::vector<std::string>& Erros);

// O número da tabela; sem linha, o padrão de quem pergunta.
float NumeroDaHabilidade(const std::vector<FNumeroDaHabilidade>& Todos, const std::string& Habilidade,
    const std::string& Numero, float Padrao);

// ── O corredor ───────────────────────────────────────────────────────────────────────────
struct FNumerosDaBrasa
{
    float Duracao = 3.f;            // s que cada ponto queima
    float MeiaLargura = 75.f;       // cm
    float Alcance = 900.f;          // cm de caminho, contando os vãos
    float Entre = 60.f;             // cm entre dois pontos
    float Dano = 3.f;               // por queimadura
    float Cada = 0.5f;              // s entre queimaduras
    float Descanso = 1.5f;          // s fora do fogo até ele voltar a interromper
};

FNumerosDaBrasa NumerosDaBrasa(const std::vector<FNumeroDaHabilidade>& Todos);

constexpr float BrasaAcimaDoChao = 60.f;    // cm: pés acima disto passam por cima do fogo
constexpr float BrasaAbaixoDoChao = 50.f;   // cm de folga para o chão torto

struct FPontoDeBrasa
{
    float X = 0, Y = 0, Z = 0;      // cm, no chão
    float Resta = 0;                // s até apagar
    bool LigadoAoAnterior = false;  // falso no primeiro ponto e depois de um vão
};

struct FRastroDeBrasa
{
    std::vector<FPontoDeBrasa> Pontos;      // na ordem em que caíram; os apagados ficam, com Resta 0
    float X = 0, Y = 0, Z = 0;      // por onde o fogo passou por último
    float Percorrido = 0;
    float DesdeOUltimo = 0;
    bool Comecou = false;
    bool TinhaChao = false;
};

// O fogo passou por aqui (o chão embaixo dele). Devolve quantos pontos caíram: num quadro lento, todos os do caminho.
int PassarOFogo(FRastroDeBrasa& Rastro, const FNumerosDaBrasa& N, float X, float Y, float Z, bool TemChao);
void AvancarBrasa(FRastroDeBrasa& Rastro, float Dt);
bool NaBrasa(const FRastroDeBrasa& Rastro, const FNumerosDaBrasa& N, float X, float Y, float ZDosPes);
bool RastroAceso(const FRastroDeBrasa& Rastro);

// ── Quem pisa ────────────────────────────────────────────────────────────────────────────
// Um por inimigo, e não um por corredor: dois corredores cruzados não queimam em dobro.
struct FPeNaBrasa
{
    float Fora = 1e9f;              // s desde que saiu do fogo; quem nunca pisou já descansou
    float Proxima = 0;              // s até a próxima queimadura
};

enum class EToqueDaBrasa
{
    Nada,
    Interrompe,                     // o primeiro passo: corta o que ele fazia
    Queima,                         // só tira vida
};

EToqueDaBrasa PisarNaBrasa(FPeNaBrasa& Pe, const FNumerosDaBrasa& N, bool Dentro, float Dt);
FAcertoEntrada AcertoDaBrasa(const FNumerosDaBrasa& N, bool Interrompe);

} // namespace Regras
} // namespace PDS
