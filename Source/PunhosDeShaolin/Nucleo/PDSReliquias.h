// PUNHOS DE SHAOLIN — as relíquias escondidas. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Duas relíquias em cada fase da história, fora do caminho (atrás de um biombo, no alto de um telhado, no fundo de um
// beco): um amuleto, um bilhete, uma placa, cada uma com um pedaço da história do templo que as cenas não contam. Quem
// passa por cima guarda para o grupo; fica no progresso (o novo jogo não zera) e se lê no bestiário, na aba
// "Relíquias", que mostra "???" até achar. A tabela é Data/Reliquias.csv.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FReliquia
{
    std::string Id;         // letras e números (vai no nome da linha do progresso)
    int Fase = 1;
    std::string Nome;       // "Amuleto do Festival"
    std::string Texto;      // o que está escrito nela, ou sobre ela
};

// Ids sem repetir, só letras e números; fase de 1 em diante; nome e texto não vazios.
std::vector<FReliquia> LerReliquias(const std::string& Csv, std::vector<std::string>& Erros);
const FReliquia* AcharReliquia(const std::vector<FReliquia>& Todas, const std::string& Id);
std::vector<const FReliquia*> ReliquiasDaFase(const std::vector<FReliquia>& Todas, int Fase);

// O que vai no progresso: os ids achados (sem repetir, na ordem em que foram achados).
struct FReliquiasAchadas
{
    std::vector<std::string> Ids;
};

// Verdadeiro se é nova (a tela avisa "relíquia encontrada").
bool GuardarReliquia(FReliquiasAchadas& Achadas, const std::string& Id);
bool TemReliquia(const FReliquiasAchadas& Achadas, const std::string& Id);
// Quantas da tabela já foram achadas (na fase dada, ou em todas com Fase 0): "1 de 2" no resultado da fase.
int ReliquiasAchadas(const std::vector<FReliquia>& Todas, const FReliquiasAchadas& Achadas, int Fase = 0);
int ReliquiasNaFase(const std::vector<FReliquia>& Todas, int Fase = 0);

// Tira do progresso os ids que a tabela não tem mais (um id renomeado): a conquista e o "N de 8" contam igual.
void PodarReliquias(FReliquiasAchadas& Achadas, const std::vector<FReliquia>& Todas);

// Progresso: "reliquia.<id>=1". Devolve falso se a chave não é de relíquia.
bool LerLinhaDasReliquias(FReliquiasAchadas& Achadas, const std::string& Chave, const std::string& Valor);
std::string EscreverReliquias(const FReliquiasAchadas& Achadas);

} // namespace Regras
} // namespace PDS
