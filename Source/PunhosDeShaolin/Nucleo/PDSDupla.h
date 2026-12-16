// PUNHOS DE SHAOLIN — o ataque em dupla: dois monges batendo no mesmo inimigo, um logo depois do outro. Regras puras,
// sem Unreal (ver PDSRegras.h).
//
// Cada inimigo guarda quem o acertou por último e há quanto tempo. Se outro monge o acerta dentro da janela, o golpe
// é "em dupla": tira um pouco mais e soma na corrente. A corrente cresce a cada troca de monge; o mesmo monge batendo
// de novo mantém a corrente viva, mas não a aumenta (é preciso alternar). Quando ela chega a CorrenteQueLanca, o golpe
// joga o inimigo para o alto (o quarto golpe, a terceira troca), para os dois emendarem no ar, e a corrente recomeça.
// Golpe que não tirou vida (defendido, esquivado, chefe protegido) não sobe a corrente nem conta: a ponte só guarda
// o estado novo se o golpe pegou. Sozinho, nunca há dupla.
#pragma once

#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

constexpr float JanelaDaDupla = 0.8f;          // s entre o golpe de um monge e o do outro
constexpr float BonusDaDupla = 1.15f;          // multiplicador do dano do golpe em dupla
constexpr int CorrenteQueLanca = 4;            // trocas seguidas (contando o primeiro golpe) que lançam o inimigo
constexpr float LancamentoDaDupla = 1300.f;    // cm/s para cima, como o terceiro soco do Long

struct FDupla
{
    int UltimoJogador = -1;                    // -1: ninguém acertou ainda (ou a janela passou)
    float Desde = 0.f;                         // s desde o último golpe de monge
    int Corrente = 0;
};

struct FAcertoEmDupla
{
    bool EmDupla = false;
    int Corrente = 0;                          // a corrente depois deste golpe (2 no primeiro golpe em dupla)
    bool Lanca = false;
};

// O tempo passa: fora da janela, a corrente se desfaz.
void AvancarDupla(FDupla& Dupla, float Dt);

// Um monge (Jogador de 0 a 3) acertou este inimigo. Jogador negativo (inimigo, armadilha) não mexe em nada.
FAcertoEmDupla AnotarGolpeNaDupla(FDupla& Dupla, int Jogador);

// O golpe com o bônus da dupla: mais dano e, no lançamento, sobe em vez de derrubar. SemLancar (alvo pesado: chefe,
// armadura, firme; o pisão; o alvo que já está no ar) leva o bônus, mas não é lançado pela dupla: o golpe segue o
// que faria (no ar, a cravada e o malabarismo).
FAcertoEntrada GolpeEmDupla(FAcertoEntrada Entrada, const FAcertoEmDupla& Dupla, bool SemLancar);

} // namespace Regras
} // namespace PDS
