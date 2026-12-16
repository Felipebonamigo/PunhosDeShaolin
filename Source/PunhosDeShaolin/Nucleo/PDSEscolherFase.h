// PUNHOS DE SHAOLIN — escolher fase: rejogar do menu uma fase da história já liberada, para buscar a medalha de
// tempo ou só pela luta. A partida avulsa não mexe na história: não libera fase, não conta para o final (Raiva ou
// Disciplina), não dá experiência, não entra no placar nem no recorde de pontos e volta ao menu no fim. O tempo, a
// medalha, as estatísticas e as conquistas valem. Regras puras, sem Unreal (ver PDSRegras.h).
#pragma once

#include "PDSFase.h"
#include "PDSMedalhas.h"

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

// Liberada: da 1 até a fase alcançada (a mais longe de sempre, que o novo jogo não apaga; não é a do "Continuar"),
// só as da história.
bool PodeEscolherFase(int FaseAlcancada, int Fase);

struct FFaseParaEscolher
{
    int Numero = 0;
    std::string Nome;
    bool Liberada = false;
    EMedalha Medalha = EMedalha::Nenhuma;
    float MelhorTempo = 0;          // s; 0 = nunca concluída
};

// As fases da história da tabela, na ordem, com o que o jogador já fez em cada uma.
std::vector<FFaseParaEscolher> FasesParaEscolher(const std::vector<FFase>& Fases, int FaseAlcancada,
                                                 const FRecordesDasFases& Recordes);

// O que uma partida conta, na história ou avulsa.
struct FRegrasDaPartida
{
    bool AvancaNaHistoria = true;   // libera a próxima fase e segue para ela
    bool ContaNoCaminho = true;     // finalizados e poupados (o final) e a experiência
    bool EntraNoPlacar = true;      // placar e recorde de pontos
    bool ContaVitoria = true;       // vencer a última fase conta como zerar
};

FRegrasDaPartida RegrasDaPartida(bool Avulsa);

} // namespace Regras
} // namespace PDS
