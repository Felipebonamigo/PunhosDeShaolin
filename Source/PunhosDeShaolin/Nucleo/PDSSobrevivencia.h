// PUNHOS DE SHAOLIN — o modo Sobrevivência. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Uma arena só, ondas sem fim, até os monges ficarem sem vidas. Cada onda tem um ORÇAMENTO que cresce com o número
// da onda e com o grupo; os tipos de Data/Sobrevivencia.csv custam pontos do orçamento e só aparecem a partir de
// uma onda (o Bruto não vem na primeira). De 5 em 5 ondas vem um chefe, em rodízio, mais forte a cada volta, e a
// onda seguinte começa com um chá no chão. Nunca há mais de MaximoNaTela inimigos vivos: o resto espera na fila e
// entra conforme os outros caem (o alvo de desempenho é 8 em tela). O recorde (onda e pontos) fica no progresso.
#pragma once

#include "PDSIa.h"
#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FTipoDaSobrevivencia
{
    std::string Tipo;           // id de Data/Lutadores.csv
    int Custo = 1;              // do orçamento da onda (chefe: 0)
    int DesdeAOnda = 1;
    bool Chefe = false;
};

std::vector<FTipoDaSobrevivencia> LerSobrevivencia(const std::string& Csv, std::vector<std::string>& Erros);

constexpr int FaseDaSobrevivencia = 10;    // o número da linha dela em Data/Fases.csv
constexpr int OndasPorChefe = 5;
constexpr int MaximoNaTela = 8;
constexpr float DescansoEntreOndas = 4.f;   // s
constexpr float VidaPorOnda = 0.06f;        // +6% de vida dos comuns por onda...
constexpr float VidaMaximaDosComuns = 2.5f; // ...até 2,5 vezes
constexpr float VidaPorVoltaDoChefe = 0.25f;

int OrcamentoDaOnda(int Onda, int Jogadores);
float VidaDosComuns(int Onda);

struct FOndaDaSobrevivencia
{
    int Numero = 0;
    std::vector<std::string> Fila;  // quem ainda vai entrar, na ordem
    std::string Chefe;              // vazio se não é onda de chefe
    float VidaDoChefe = 1.f;        // multiplica a do grupo (MultiplicadorDoChefe)
    bool ChaNoComeco = false;       // a onda depois de um chefe
};

FOndaDaSobrevivencia GerarOnda(const std::vector<FTipoDaSobrevivencia>& Tipos, int Onda, int Jogadores, FAleatorio& Sorteio);
// Quem entra agora: da frente da fila, até completar MaximoNaTela vivos (o chefe conta como um).
std::vector<std::string> QuemEntraAgora(FOndaDaSobrevivencia& Onda, int Vivos);

// ── Andamento ────────────────────────────────────────────────────────────────────────────
enum class EEtapaDaSobrevivencia { Descanso, Lutando };
enum class EEventoDaSobrevivencia { Nada, OndaComecou, OndaVencida };

struct FSobrevivencia
{
    int Onda = 0;                   // a atual (ou a última vencida, no descanso)
    int Vencidas = 0;
    EEtapaDaSobrevivencia Etapa = EEtapaDaSobrevivencia::Descanso;
    float Tempo = 0;                // s na etapa
};

// Um quadro. `FilaVazia`: ninguém mais esperando para entrar na onda atual.
EEventoDaSobrevivencia AvancarSobrevivencia(FSobrevivencia& S, float Dt, int InimigosVivos, bool FilaVazia);

// ── Recorde ──────────────────────────────────────────────────────────────────────────────
struct FRecordeDaSobrevivencia
{
    long long Onda = 0;             // ondas vencidas
    long long Pontos = 0;
};

// Anota a partida; devolve true se bateu o recorde de ondas ou de pontos.
bool AnotarSobrevivencia(FRecordeDaSobrevivencia& Recorde, int Vencidas, long long Pontos);
bool LerLinhaDaSobrevivencia(FRecordeDaSobrevivencia& Recorde, const std::string& Chave, const std::string& Valor);
std::string EscreverSobrevivencia(const FRecordeDaSobrevivencia& Recorde);

} // namespace Regras
} // namespace PDS
