// PUNHOS DE SHAOLIN — o placar local, como no fliperama: os dez melhores da história e da Sobrevivência, com três
// letras de quem jogou. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O placar é do grupo: os pontos somados de quem jogou a partida. Entra quem passa do décimo (no empate, quem chegou
// antes fica na frente). As letras começam nas últimas usadas e se escolhem com o direcional, letra por letra.
#pragma once

#include <string>
#include <vector>

namespace PDS
{
namespace Regras
{

enum class EModoDoPlacar { Historia, Sobrevivencia };
constexpr int ModosDoPlacar = 2;
constexpr int TamanhoDoPlacar = 10;
constexpr int LetrasDasIniciais = 3;

struct FLinhaDoPlacar
{
    std::string Iniciais = "AAA";
    long long Pontos = 0;
    int Alcance = 0;            // as fases vencidas (história; 4 é o jogo zerado) ou as ondas vencidas (Sobrevivência)
    int Jogadores = 1;
    std::string Monges;         // "long+shen", na ordem dos jogadores
};

struct FPlacar
{
    std::vector<FLinhaDoPlacar> Linhas[ModosDoPlacar];   // do melhor para o pior, no máximo TamanhoDoPlacar
    std::string UltimasIniciais = "AAA";
};

// A posição (0 a 9) que estes pontos pegariam; -1 se não entram (zero não entra).
int PosicaoNoPlacar(const FPlacar& Placar, EModoDoPlacar Modo, long long Pontos);
// Põe a linha no lugar dela (o décimo sai); devolve a posição ou -1.
int InserirNoPlacar(FPlacar& Placar, EModoDoPlacar Modo, const FLinhaDoPlacar& Linha);

// As letras que valem: A a Z e 0 a 9.
bool IniciaisValidas(const std::string& Iniciais);

struct FEditorDeIniciais
{
    std::string Letras = "AAA";
    int Cursor = 0;             // a letra sendo escolhida
    bool Pronto = false;
};

FEditorDeIniciais ComecarIniciais(const std::string& Ultimas);
void MudarLetra(FEditorDeIniciais& Editor, int Passo);      // +1 ou -1, dá a volta (Z, 0... 9, A)
void ConfirmarLetra(FEditorDeIniciais& Editor);             // a seguinte; depois da terceira, pronto
void VoltarLetra(FEditorDeIniciais& Editor);                // a anterior (na primeira, nada)

// No progresso: "placar.<modo>.<n>=INI|pontos|alcance|jogadores|monges" e "placar.iniciais=INI".
bool LerLinhaDoPlacar(FPlacar& Placar, const std::string& Chave, const std::string& Valor);
std::string EscreverPlacar(const FPlacar& Placar);

} // namespace Regras
} // namespace PDS
