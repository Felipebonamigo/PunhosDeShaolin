// PUNHOS DE SHAOLIN — o desafio do dia: a arena da Sobrevivência com dois modificadores sorteados pela data (o mesmo
// sorteio para todo mundo no mesmo dia, sem internet) e um recorde só daquele dia. Regras puras, sem Unreal (ver
// PDSRegras.h).
#pragma once

#include "PDSIa.h"

#include <cstdint>
#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FModificador
{
    std::string Id;
    std::string Nome;
    std::string Descricao;
    std::string Grupo;          // dois do mesmo grupo nunca saem juntos (ex.: "vida": mais vida e menos vida)
    float VidaDosInimigos = 1;
    float DanoDosInimigos = 1;
    float VelocidadeDosInimigos = 1;
    float ChanceDeElite = 0;    // somada à chance da onda
    float Pontos = 1;
    bool SemCha = false;        // nenhum chá aparece (o do descanso, o dos inimigos e o dos vasos)
};

// Multiplicadores entre 0,25 e 4, chance de elite entre 0 e 1, ids sem repetir, grupo preenchido.
std::vector<FModificador> LerModificadores(const std::string& Csv, std::vector<std::string>& Erros);

struct FData
{
    int Ano = 2026;
    int Mes = 1;
    int Dia = 1;
};

bool DataValida(const FData& Data);
std::string TextoDaData(const FData& Data);          // "2026-12-08"
bool LerData(const std::string& Texto, FData& Saida);
uint32_t SementeDoDia(const FData& Data);

constexpr int ModificadoresPorDia = 2;

// Os do dia, sem repetir grupo. Menos se a tabela não tiver grupos bastantes.
std::vector<FModificador> ModificadoresDoDia(const std::vector<FModificador>& Todos, const FData& Data);

struct FEfeitoDoDia
{
    float VidaDosInimigos = 1;
    float DanoDosInimigos = 1;
    float VelocidadeDosInimigos = 1;
    float ChanceDeElite = 0;
    float Pontos = 1;
    bool SemCha = false;
};

FEfeitoDoDia SomarModificadores(const std::vector<FModificador>& DoDia);

// O recorde do dia (o de outro dia some) e em quantos dias diferentes já jogou.
struct FRecordeDoDia
{
    std::string Data;           // vazio: nunca jogou
    long long Ondas = 0;
    long long Pontos = 0;
    long long DiasJogados = 0;
};

// Devolve true se bateu o recorde do dia (de ondas ou de pontos).
bool AnotarDesafioDoDia(FRecordeDoDia& Recorde, const FData& Hoje, long long Ondas, long long Pontos);
// O recorde de hoje (zerado se o guardado é de outro dia).
FRecordeDoDia RecordeDeHoje(const FRecordeDoDia& Recorde, const FData& Hoje);

bool LerLinhaDoDesafioDoDia(FRecordeDoDia& Recorde, const std::string& Chave, const std::string& Valor);
std::string EscreverDesafioDoDia(const FRecordeDoDia& Recorde);

} // namespace Regras
} // namespace PDS
