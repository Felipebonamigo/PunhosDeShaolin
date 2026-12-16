// PUNHOS DE SHAOLIN — o tempo de cada fase, as medalhas e o recorde por fase. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O relógio da fase só anda com a luta correndo (não nas cenas, no resultado nem na pausa). No fim, o tempo dá a
// medalha pela tabela Data/Medalhas.csv (ouro, prata, bronze, ou nenhuma), e o progresso guarda o melhor tempo, os
// melhores pontos e a melhor medalha de cada fase. Jogar de novo uma fase já vencida vale para bater o próprio tempo.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EMedalha { Nenhuma, Bronze, Prata, Ouro };

struct FMetaDaFase
{
    int Fase = 0;
    float Ouro = 0;             // s: no máximo isto para cada medalha
    float Prata = 0;
    float Bronze = 0;
};

// Ouro < Prata < Bronze, todos positivos, uma linha por fase.
std::vector<FMetaDaFase> LerMedalhas(const std::string& Csv, std::vector<std::string>& Erros);
const FMetaDaFase* AcharMeta(const std::vector<FMetaDaFase>& Metas, int Fase);
EMedalha MedalhaDoTempo(const FMetaDaFase& Meta, float Tempo);

struct FRecordeDaFase
{
    int Fase = 0;
    float MelhorTempo = 0;      // s; 0 = nunca concluída
    long long MelhorPontos = 0;
    EMedalha Medalha = EMedalha::Nenhuma;
};

struct FRecordesDasFases
{
    std::vector<FRecordeDaFase> Fases;
};

const FRecordeDaFase* RecordeDaFase(const FRecordesDasFases& Recordes, int Fase);

struct FFaseAnotada
{
    EMedalha Medalha = EMedalha::Nenhuma;
    bool TempoNovo = false;     // bateu o melhor tempo (ou é a primeira vez)
    bool MedalhaNova = false;   // medalha melhor que a de antes
};

FFaseAnotada AnotarFase(FRecordesDasFases& Recordes, const std::vector<FMetaDaFase>& Metas, int Fase, float Tempo, long long Pontos);
int MedalhasDe(const FRecordesDasFases& Recordes, EMedalha Medalha);   // quantas fases com esta medalha
// Com as metas de agora (a tabela mudou): o melhor tempo de cada fase pode valer uma medalha melhor que a guardada.
// A medalha só sobe (meta apertada não tira o que o jogador ganhou). Devolve true se alguma subiu.
bool SubirMedalhasPelasMetas(FRecordesDasFases& Recordes, const std::vector<FMetaDaFase>& Metas);

bool LerLinhaDasMedalhas(FRecordesDasFases& Recordes, const std::string& Chave, const std::string& Valor);
std::string EscreverMedalhas(const FRecordesDasFases& Recordes);
const char* NomeDaMedalha(EMedalha Medalha);

} // namespace Regras
} // namespace PDS
