// PUNHOS DE SHAOLIN — armas do cenário: o monge pega do chão um bastão de treino, uma lança quebrada, um jarro...
// Cada uma aguenta alguns acertos e quebra; dá para arremessar. Só os monges pegam. Regras puras, sem Unreal (ver
// PDSRegras.h). A tabela é Data/Armas.csv.
#pragma once

#include "PDSIa.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FArma
{
    std::string Id;
    std::string Nome;
    int Usos = 1;               // acertos até quebrar (o golpe no vazio não gasta)
    float Dano = 0;             // de cada golpe com ela (no lugar do soco)
    float Alcance = 0;          // cm a mais que o soco
    ENatureza Natureza = ENatureza::Pancada;
    float DanoDoArremesso = 0;
    bool Derruba = false;       // o golpe com ela derruba
    bool QuebraAoArremessar = false;
    std::vector<int> Fases;     // onde aparece (no chão e caindo de inimigo)
};

// Usos de 1 a 50, danos positivos, alcance de 0 a 300, natureza pancada, corte ou fogo, ao menos uma fase.
std::vector<FArma> LerArmas(const std::string& Csv, std::vector<std::string>& Erros);
const FArma* AcharArma(const std::vector<FArma>& Armas, const std::string& Id);

struct FArmaNaMao
{
    std::string Id;             // vazio: mão livre
    int Usos = 0;
};

FArmaNaMao PegarArma(const FArma& Arma);
bool TemArma(const FArmaNaMao& Mao);
// Um acerto com a arma: gasta um uso; devolve true se ela quebrou (a mão fica livre).
bool GastarArma(FArmaNaMao& Mao);
// Arremessou: a mão fica livre; devolve true se a arma quebra no impacto (senão cai no chão de novo).
bool ArremessarArma(FArmaNaMao& Mao, const FArma& Arma);

FAcertoEntrada AcertoDaArma(const FArma& Arma);
FAcertoEntrada AcertoDoArremesso(const FArma& Arma);

constexpr float RecuoDaArma = 350.f;
constexpr float RecuoDoArremesso = 700.f;
constexpr float ChanceDeCairArma = 0.08f;   // de um inimigo comum derrotado

// As da fase; e a que cai de um inimigo derrotado ("" = nenhuma).
std::vector<FArma> ArmasDaFase(const std::vector<FArma>& Armas, int Fase);
std::string ArmaQueCai(const std::vector<FArma>& Armas, int Fase, FAleatorio& Aleatorio);

} // namespace Regras
} // namespace PDS
