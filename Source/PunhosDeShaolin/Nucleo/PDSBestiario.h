// PUNHOS DE SHAOLIN — bestiário: uma ficha para cada inimigo. A ficha aparece na primeira vez que o grupo derrota
// aquele tipo (antes, só a silhueta e "???"); a dica de como vencê-lo aparece depois de algumas derrotas. Conta os
// derrotados de cada tipo, na história e na arena. Regras puras, sem Unreal (ver PDSRegras.h). A tabela é
// Data/Bestiario.csv; o nome e os números vêm de Data/Lutadores.csv.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FFichaDoBestiario
{
    std::string Id;                 // linha de Data/Lutadores.csv
    std::string Descricao;          // quem é, em uma ou duas frases
    std::string Dica;               // como vencer
    int DerrotasParaDica = 5;       // derrotas até a dica aparecer
};

// Ids sem repetir e que existam entre os lutadores dados (vazio: não confere); textos não vazios; dica entre 1 e 100.
std::vector<FFichaDoBestiario> LerBestiario(const std::string& Csv, const std::vector<std::string>& Lutadores,
                                            std::vector<std::string>& Erros);
const FFichaDoBestiario* AcharFicha(const std::vector<FFichaDoBestiario>& Fichas, const std::string& Id);

struct FDerrotasDoTipo
{
    std::string Id;
    long long Quantas = 0;
};

// O que vai no progresso: quantos de cada tipo o grupo já derrotou (o novo jogo não zera).
struct FBestiario
{
    std::vector<FDerrotasDoTipo> Tipos;
};

// Devolve verdadeiro se é a primeira derrota deste tipo (a ficha acabou de aparecer).
bool AnotarDerrota(FBestiario& Bestiario, const std::string& Id);
long long DerrotasDe(const FBestiario& Bestiario, const std::string& Id);

enum class EEstadoDaFicha
{
    Escondida,      // nunca derrotado: silhueta e "???"
    Revelada,       // nome e descrição
    ComDica,        // e a dica
};

EEstadoDaFicha EstadoDaFicha(const FFichaDoBestiario& Ficha, const FBestiario& Bestiario);
// Quantas fichas da tabela já apareceram (para "7 de 11" na tela e para a conquista).
int FichasReveladas(const std::vector<FFichaDoBestiario>& Fichas, const FBestiario& Bestiario);
// Devolve verdadeiro se esta derrota fez a dica aparecer (a tela avisa "dica nova no bestiário").
bool DicaAcabouDeAparecer(const FFichaDoBestiario& Ficha, const FBestiario& Bestiario);

// Progresso: "bestiario.<id>=quantas". Devolve falso se a chave não é do bestiário.
bool LerLinhaDoBestiario(FBestiario& Bestiario, const std::string& Chave, const std::string& Valor);
std::string EscreverBestiario(const FBestiario& Bestiario);

} // namespace Regras
} // namespace PDS
