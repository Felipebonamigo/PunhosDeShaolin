// PUNHOS DE SHAOLIN — desafios de combo na sala de treino. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada monge tem uma lista de desafios (Data/Desafios.csv), em ordem: uma sequência de ações que o jogador faz no
// boneco de treino. As ações são os golpes que ACERTAM (soco1, chute, joelhada...), os especiais e poderes quando
// saem (especial, garraFlamejante...) e os eventos agarrar, arremessar, esquiva (perfeita) e finalizar.
//   - cada passo precisa vir em até JanelaEntrePassos s do anterior; demorou, recomeça do primeiro. Antes de
//     "finalizar" a janela é JanelaAteFinalizar: o boneco ainda tem de cair, levantar e ficar tonto;
//   - uma ação fora da ordem recomeça (se ela for o primeiro passo, já conta como ele);
//   - a mesma ação repetida logo em seguida (um golpe que acerta duas vezes) é eco e não conta.
// Feito o desafio, vem o próximo da lista. Os feitos ficam no progresso ("desafio.<id>=sim").
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FDesafio
{
    std::string Id;
    std::string Lutador;
    int Ordem = 0;
    std::string Nome;
    std::vector<std::string> Passos;
    std::string Dica;
};

// Os desafios saem por lutador e por ordem.
std::vector<FDesafio> LerDesafios(const std::string& Csv, std::vector<std::string>& Erros);
std::vector<FDesafio> DesafiosDoLutador(const std::vector<FDesafio>& Todos, const std::string& Lutador);
// As ações que não são golpe (o resto dos passos tem de ser golpe do lutador em Data/Golpes.csv). Ações e passos
// se comparam sem caixa (MesmoId): no jogo empacotado, a ação vem de um FName ("Chute" e "chute" são o mesmo).
bool EhEventoDeDesafio(const std::string& Acao);

constexpr float JanelaEntrePassos = 1.5f;   // s
constexpr float JanelaAteFinalizar = 3.5f;  // s, quando o próximo passo é "finalizar"
constexpr float EcoDoMesmoGolpe = 0.3f;     // s

// A janela para o passo de índice Passo (o próximo a fazer) do desafio.
float JanelaDoPasso(const FDesafio& Desafio, int Passo);

struct FTreinoDeDesafio
{
    int Passo = 0;              // quantos passos do desafio atual já foram
    float Tempo = 0;            // s desde o último passo
    float Janela = JanelaEntrePassos;   // s que o próximo passo tem (JanelaDoPasso)
    std::string UltimaAcao;
    float TempoDaUltima = 1e9f; // s desde a última ação aceita (para o eco)
};

enum class EResultadoDoDesafio { Ignorado, Avancou, Errou, Completou };

// Uma ação do jogador. Completou: o treino volta ao passo 0 (a ponte passa ao próximo desafio).
EResultadoDoDesafio AvisarAcaoDoDesafio(FTreinoDeDesafio& Treino, const FDesafio& Desafio, const std::string& Acao);
// Um quadro. Devolve true se a janela passou e o desafio recomeçou.
bool AvancarDesafio(FTreinoDeDesafio& Treino, float Dt);

// ── Progresso ────────────────────────────────────────────────────────────────────────────
struct FDesafiosFeitos
{
    std::vector<std::string> Ids;
};

bool DesafioFeito(const FDesafiosFeitos& Feitos, const std::string& Id);
bool MarcarDesafio(FDesafiosFeitos& Feitos, const std::string& Id);   // true se é novo
// O primeiro desafio do lutador ainda não feito (ou -1 se fez todos), índice em DesafiosDoLutador.
int ProximoDesafio(const std::vector<FDesafio>& DoLutador, const FDesafiosFeitos& Feitos);
bool LerLinhaDosDesafios(FDesafiosFeitos& Feitos, const std::string& Chave, const std::string& Valor);
std::string EscreverDesafios(const FDesafiosFeitos& Feitos);

} // namespace Regras
} // namespace PDS
