// PUNHOS DE SHAOLIN — as dicas que ensinam jogando. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O jogo tem muita coisa para descobrir (esquiva perfeita, finalização, Fúria, Golpe Conjunto, levantar o
// companheiro). Em vez de um tutorial, uma dica curta aparece na hora em que ela serve: a ponte avisa um GATILHO
// ("inimigoTonto", "chiCheio", "companheiroCaido"...) e, se houver dica para ele ainda não vista bastante, ela entra
// na fila. Uma de cada vez, com um respiro entre elas; dica que esperou demais na fila perdeu a hora e sai. Quantas
// vezes cada uma já apareceu fica no progresso ("dica.<id>=N"), para não repetir a cada partida; apagar o
// progresso as traz de volta. Os textos usam marcas de botão ({soco}, {agarrar}, {poder}...) que a interface troca
// pelo desenho do botão do controle ou da tecla.
#pragma once

#include "PDSRegras.h"

#include <string>
#include <utility>
#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float RespiroEntreDicas = 4.f;    // s sem dica depois que uma some
constexpr float EsperaMaximaNaFila = 12.f;  // s na fila (uma dica na tela e o respiro cabem): passou, perdeu a hora

struct FDica
{
    std::string Id;
    std::string Gatilho;
    std::string Texto;
    int Vezes = 1;              // quantas vezes, no máximo, ela aparece (somando todas as partidas)
    int Prioridade = 0;         // maior passa na frente na fila
    float Duracao = 4.f;        // s na tela
};

std::vector<FDica> LerDicas(const std::string& Csv, std::vector<std::string>& Erros);
const FDica* AcharDica(const std::vector<FDica>& Todas, const std::string& Id);

// Quantas vezes cada dica já apareceu (vai no progresso).
struct FDicasVistas
{
    std::vector<std::pair<std::string, int>> Vezes;
};

int VezesVista(const FDicasVistas& Vistas, const std::string& Id);

struct FNaFila
{
    std::string Id;
    float Esperando = 0;
    int Jogador = -1;           // quem disparou (os botões do texto são os do aparelho dele); -1: dica do grupo
    bool Urgente = false;       // passa na frente de tudo e tira a da tela (a cena final do chefe não espera)
};

struct FMostradorDeDicas
{
    std::string Atual;          // vazio: nenhuma na tela
    int JogadorAtual = -1;
    float Resta = 0;            // s até a atual sumir
    float Respiro = 0;          // s até poder mostrar a próxima
    std::vector<FNaFila> Fila;
};

// A ponte avisa um gatilho. Põe na fila as dicas dele que ainda podem aparecer (sem repetir a que já está na fila ou
// na tela). Com as dicas desligadas nas opções, a ponte simplesmente não avisa. Urgente: a dica entra na frente,
// sem respiro, e a que estiver na tela sai no próximo passo (a hora dela é agora ou nunca).
void AvisarGatilho(const std::vector<FDica>& Todas, const FDicasVistas& Vistas, FMostradorDeDicas& Mostrador,
                   const std::string& Gatilho, int Jogador = -1, bool Urgente = false);

enum class EEventoDaDica { Mostrar, Esconder };

struct FEventoDaDica
{
    EEventoDaDica Tipo = EEventoDaDica::Mostrar;
    std::string Id;
    int Jogador = -1;
};

// Passa o tempo: esconde a atual quando acaba (ou quando chega uma urgente), tira da fila as que perderam a hora,
// mostra a próxima (a urgente; senão a de maior prioridade; empate, a que chegou antes) e conta a vez dela.
std::vector<FEventoDaDica> AvancarDicas(const std::vector<FDica>& Todas, FDicasVistas& Vistas,
                                        FMostradorDeDicas& Mostrador, float Dt);

// Troca de fase ou volta ao menu: a tela e a fila se esvaziam (as vistas ficam).
void LimparMostrador(FMostradorDeDicas& Mostrador);

bool LerLinhaDasDicas(FDicasVistas& Vistas, const std::string& Chave, const std::string& Valor);
std::string EscreverDicas(const FDicasVistas& Vistas);

} // namespace Regras
} // namespace PDS
