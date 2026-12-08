// PUNHOS DE SHAOLIN — os trajes dos monges: o padrão e os que as conquistas liberam (vencer um chefe, um final...).
// Cada jogador escolhe o seu na tela de escolha. Só muda a aparência. Regras puras, sem Unreal (ver PDSRegras.h).
#pragma once

#include "PDSProgresso.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

struct FTraje
{
    std::string Id;
    std::string Monge;          // long, shen
    int Ordem = 0;              // na lista do monge; o de ordem 1 é o padrão
    std::string Nome;
    std::string Descricao;
    std::string Conquista;      // vazio: sempre liberado
};

// Por monge: ordens sem repetir, começando em 1, e o de ordem 1 sem conquista. Ids sem repetir.
std::vector<FTraje> LerTrajes(const std::string& Csv, std::vector<std::string>& Erros);
// Os do monge, em ordem.
std::vector<FTraje> TrajesDoMonge(const std::vector<FTraje>& Trajes, const std::string& Monge);
bool TrajeLiberado(const FTraje& Traje, const std::vector<std::string>& ConquistasGanhas);
int TrajesLiberados(const std::vector<FTraje>& Trajes, const std::string& Monge, const std::vector<std::string>& ConquistasGanhas);

// Passa para o próximo traje liberado do monge do jogador (Passo +1 ou -1, dá a volta). Jogador de 1 a 4, só quem
// entrou e não confirmou.
void MudarTraje(FEscolha& Escolha, int Jogador, int Passo, const std::vector<FTraje>& Trajes, const std::vector<std::string>& ConquistasGanhas);
// O traje do jogador; nulo se ele não entrou ou o monge não tem trajes. Índice fora da lista cai no padrão.
const FTraje* TrajeDoJogador(const FEscolha& Escolha, int Jogador, const std::vector<FTraje>& Trajes);

} // namespace Regras
} // namespace PDS
