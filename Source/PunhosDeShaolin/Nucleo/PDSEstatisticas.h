// PUNHOS DE SHAOLIN — a tela de estatísticas do menu: os números que o progresso já guarda (tempo jogado, inimigos,
// finalizações, recordes, coleção), em linhas prontas para mostrar, com o texto em português (tempo, milhar com
// ponto). Regras puras, sem Unreal (ver PDSRegras.h).
#pragma once

#include "PDSProgresso.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// "45 s", "12 min", "3 h 05 min".
std::string TextoDoTempo(long long Segundos);
// Relógio de recorde: "4:07.25" (minutos:segundos.centésimos); "1:02:03.00" acima de uma hora.
std::string TextoDoRelogio(long long Milissegundos);
// Milhar com ponto: "12.345", "-1.000".
std::string TextoDoNumero(long long Numero);

struct FLinhaDeEstatistica
{
    std::string Grupo;      // Jornada, Combate, Coleção, Arenas
    std::string Rotulo;
    std::string Valor;
};

// Os totais que o progresso não sabe (vêm das tabelas): conquistas e fichas do bestiário.
struct FTotaisDasTabelas
{
    int Conquistas = 0;
    int Fichas = 0;
    int FichasReveladas = 0;
};

std::vector<FLinhaDeEstatistica> LinhasDasEstatisticas(const FProgresso& Progresso, const FTotaisDasTabelas& Totais);

} // namespace Regras
} // namespace PDS
