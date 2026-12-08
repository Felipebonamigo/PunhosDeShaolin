// PUNHOS DE SHAOLIN — inimigos de elite: a mesma Sombra ou o mesmo Bruto, mas marcado (Veterano, Veloz, Couraçado,
// Furioso), com mais vida, mais dano ou mais pressa, e valendo mais pontos. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O sorteio vem por onda: a chance cresce com a fase, com a onda e com a dificuldade; nunca no treino, nunca no chefe,
// no máximo duas elites por onda. A tabela é Data/Elites.csv.
#pragma once

#include "PDSAcessibilidade.h"
#include "PDSIa.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FElite
{
    std::string Id;
    std::string Nome;           // vai antes do nome do inimigo na barra de vida: "Sombra Veterana" é o Blueprint que monta
    float Vida = 1;             // multiplicadores sobre a linha de Data/Lutadores.csv
    float Dano = 1;
    float Velocidade = 1;
    float Pontos = 1;
    bool Armadura = false;      // aguenta o golpe sem cambalear (como o Bruto)
    FCor Cor;                   // o brilho que marca a elite (no contorno e nos olhos)
    int FaseMinima = 1;         // aparece a partir desta fase
    float Peso = 1;             // no sorteio entre as elites possíveis
};

// Multiplicadores entre 0,25 e 4; cor em hexadecimal (RRGGBB); peso positivo; ids sem repetir.
std::vector<FElite> LerElites(const std::string& Csv, std::vector<std::string>& Erros);
const FElite* AcharElite(const std::vector<FElite>& Elites, const std::string& Id);
bool LerCorHex(const std::string& Texto, FCor& Saida);

constexpr int MaximoDeElitesPorOnda = 2;
constexpr float ChanceMaximaDeElite = 0.35f;

// Dificuldade: 0 fácil, 1 normal, 2 difícil. Onda conta de 0. Fase 0 (treino): nunca. Fase 1: só da terceira onda.
float ChanceDeElite(int Fase, int Onda, int Dificuldade);
// Na Sobrevivência (onda conta de 1): cresce devagar com a onda.
float ChanceDeEliteNaSobrevivencia(int Onda, int Dificuldade);

// Para cada inimigo comum que nasce, a elite dele ("" = comum). Ordem igual à de Quem.
std::vector<std::string> SortearElites(const std::vector<FElite>& Elites, size_t Quantos, int Fase, float Chance, FAleatorio& Aleatorio);

// O lutador com a elite aplicada (vida, velocidade, pontos arredondados, armadura). O dano fica com a ponte.
FLutador AplicarElite(const FLutador& Base, const FElite& Elite);

} // namespace Regras
} // namespace PDS
