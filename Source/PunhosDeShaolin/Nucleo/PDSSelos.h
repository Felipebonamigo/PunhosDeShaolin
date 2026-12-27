// PUNHOS DE SHAOLIN — o puzzle da Torre, os quatro selos (docs/historia-longa.md, seção 9). Regras puras, sem Unreal.
//
// Quatro selos fecham a porta do alto, e cada um pede um golpe: fraco, forte, arremesso e poder. Só um fica aceso por vez, nessa ordem.
//   - O golpe errado no selo aceso é um erro (e a ponte chama um raio). O que já quebrou continua quebrado.
//   - Bater num selo apagado não faz nada, e com um inimigo ao pé do aceso o golpe errado não conta: luta-se em volta deles sem medo.
//   - Uma sequência de golpes errados conta como um erro só.
//   - O do arremesso pede alguém para jogar e o do poder pede chi: a ponte garante os dois, para dar sempre para resolver, mesmo sozinho.
//   - Ninguém fica preso: a dica e a abertura sem prêmio vêm nas mesmas horas do puzzle dos sinos.
#pragma once

#include "PDSRegras.h"
#include "PDSSinos.h"

namespace PDS
{
namespace Regras
{

constexpr int QuantosSelos = 4;

enum class EGolpeDoSelo { Fraco, Forte, Arremesso, Poder };

struct FPuzzleDosSelos
{
    bool Acordado = false;      // alguém chegou à porta
    bool Aberto = false;
    bool ComPremio = false;     // quebrou os quatro, não foi o tempo
    int Passo = 0;              // quantos já quebraram: o selo aceso
    int Erros = 0;
    float Tempo = 0.f;          // s desde que acordou
    float DesdeOErro = 1e9f;
};

enum class EEventoDosSelos { Nada, Quebrou, Errado, Resolvido };

struct FAvancoDosSelos
{
    bool AcendeuDica = false;
    bool AbriuSozinho = false;
};

EGolpeDoSelo GolpeDoSelo(int Selo);
void AcordarSelos(FPuzzleDosSelos& Puzzle);
// O que o golpe do monge é para o selo (o arremesso não é golpe: quem sabe dele é a ponte).
EGolpeDoSelo QueGolpeE(const FGolpe& Golpe);
// LutandoAli: há um inimigo de pé junto do selo, e o golpe que sobra na pedra não é erro.
EEventoDosSelos BaterNoSelo(FPuzzleDosSelos& Puzzle, int Selo, EGolpeDoSelo Golpe, bool LutandoAli = false);
FAvancoDosSelos AvancarSelos(FPuzzleDosSelos& Puzzle, float Dt);
// O selo da vez, ou -1 (dormindo ou aberto).
int SeloAceso(const FPuzzleDosSelos& Puzzle);
bool PedeAlguemParaArremessar(const FPuzzleDosSelos& Puzzle);
bool PedeChi(const FPuzzleDosSelos& Puzzle);
// A dica: o selo aceso mostra, em luz, o movimento que pede.
bool MostraODesenho(const FPuzzleDosSelos& Puzzle);

} // namespace Regras
} // namespace PDS
